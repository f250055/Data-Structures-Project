#include "EnergyMindSystem.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
using namespace std;

// critical devices run all day; others are off at night, half on during the day,
// full in the evening peak and low at 23:00.
static double dutyFactor(const Device& d, int hourOfDay) {
	if (d.getPriority() == 1) {
		return 1.0;
	}
	if (hourOfDay <= 7) {
		return 0.0;
	}
	if (hourOfDay <= 16) {
		return 0.5;
	}
	if (hourOfDay <= 22) {
		return 1.0;
	}
	return 0.2;
}

// srand to produce readings
EnergyMindSystem::EnergyMindSystem() {
	srand(42);
}

// free every Device that addDevice allocated
EnergyMindSystem::~EnergyMindSystem() {
	DynamicArray<Device*> all;
	deviceIndex.inorder(all);
	for (int i = 0; i < all.getSize(); i++) {
		delete all[i];
	}
}


// Add a room The id must equal the next index (id == index == graph node).
// Returns false if the id is wrong or the capacity is not positive
bool EnergyMindSystem::addRoom(int id, const string& name, double capacityKW) {
	if (id != rooms.getSize() || capacityKW <= 0 || name.empty()) {
		return false;
	}
	rooms.push_back(Room(id, name, capacityKW));
	network.addNode();
	return true;
}

// Link two rooms in both directions. Returns false if a room is missing,
// both are the same room, or the capacity is not positive
bool EnergyMindSystem::connectRooms(int roomA, int roomB, double linkCapacity) {
	int n = rooms.getSize();
	if (roomA < 0 || roomA >= n || roomB < 0 || roomB >= n || roomA == roomB || linkCapacity <= 0) {
		return false;
	}
	network.addEdge(roomA, roomB, linkCapacity);
	return true;
}

int EnergyMindSystem::getRoomCount() const {
	return rooms.getSize();
}

const DynamicArray<Room>& EnergyMindSystem::getRooms() const {
	return rooms;
}

// Register a device The system stores its own copy.
// Returns false for a duplicate ID, a duplicate name, an empty name or a missing room.
// Hash table, BST and room list are updated together
bool EnergyMindSystem::addDevice(const Device& d) {
	if (d.getName().empty()) {
		return false;
	}
	if (d.getRoomId() < 0 || d.getRoomId() >= rooms.getSize()) {
		return false;
	}
	if (devices.contains(d.getId()) || deviceIndex.search(d.getName()) != nullptr) {
		return false;
	}
	Device* p = new Device(d);
	devices.insert(p->getId(), p);
	deviceIndex.insert(p->getName(), p);
	rooms[p->getRoomId()].addDevice(p->getId());
	return true;
}

// Remove a device from the hash table, the BST and its room, then free it.
// Readings already recorded stay in the AVL tree
// Returns false if the ID is unknown
bool EnergyMindSystem::removeDevice(int id) {
	Device** found = devices.search(id);
	if (found == nullptr) {
		return false;
	}
	Device* p = *found;
	int roomId = p->getRoomId();
	string name = p->getName();

	devices.remove(id);
	deviceIndex.deleteNode(name);
	if (roomId >= 0 && roomId < rooms.getSize()) {
		rooms[roomId].removeDevice(id);
	}
	delete p;
	return true;
}

Device* EnergyMindSystem::findDevice(int id) const {
	Device* const* p = devices.search(id);
	return p == nullptr ? nullptr : *p;
}

Device* EnergyMindSystem::findDeviceByName(const string& name) {
	Device** p = deviceIndex.search(name);
	return p == nullptr ? nullptr : *p;
}

// Devices in alphabetical order of name.
DynamicArray<Device*> EnergyMindSystem::listDevicesSorted() const {
	DynamicArray<Device*> out;
	deviceIndex.inorder(out);
	return out;
}

int EnergyMindSystem::getDeviceCount() const {
	return devices.getSize();
}


// Validate, find the device, store the reading in the AVL tree, update the device total
bool EnergyMindSystem::recordReading(int deviceId, long timestamp, double kWh) {
	if (!(kWh >= 0) || timestamp < 0) {          // !(kWh >= 0)
		return false;
	}
	Device* d = findDevice(deviceId);
	if (d == nullptr) {
		return false;
	}
	readings.insert(timestamp, EnergyReading(deviceId, timestamp, kWh));
	d->updateUsage(kWh);
	return true;
}

// Generate hourly readings for every device for hours 0..hours-1
// kWh = rated power * duty factor * random. Zero-duty hours are skipped.
// Every reading goes through recordReading. Returns the number of readings stored.
int EnergyMindSystem::simulateReadings(int hours) {
	if (hours <= 0) {
		return 0;
	}
	DynamicArray<Device*> all;
	deviceIndex.inorder(all);
	int count = 0;
	for (long h = 0; h < hours; h++) {
		int hourOfDay = (int)(h % 24);
		for (int i = 0; i < all.getSize(); i++) {
			Device* d = all[i];
			double duty = dutyFactor(*d, hourOfDay);
			if (duty <= 0.0) {
				continue;
			}
			double randomFactor = 0.7 + 0.3 * (rand() / (double)RAND_MAX);
			if (recordReading(d->getId(), h, d->getRatedPowerKW() * duty * randomFactor)) {
				count++;
			}
		}
	}
	return count;
}

// Every reading with t1 <= timestamp <= t2 and their total kWh.
// An invalid window gives a empty dynamic array
DynamicArray<EnergyReading> EnergyMindSystem::usageInRange(long t1, long t2, double& totalKWh) const {
	DynamicArray<EnergyReading> result;
	totalKWh = 0.0;
	if (t1 < 0 || t2 < t1) {
		return result;
	}
	readings.rangeQuery(t1, t2, result);
	for (int i = 0; i < result.getSize(); i++) {
		totalKWh += result[i].getConsumption();
	}
	return result;
}

// the k devices with the highest total usage, heaviest first.
// RankItem.id = device ID, RankItem.value = total kWh

DynamicArray<RankItem> EnergyMindSystem::getTopConsumers(int k) {
	DynamicArray<RankItem> result;
	if (k <= 0) {
		return result;
	}
	DynamicArray<Device*> all;
	deviceIndex.inorder(all);
	int n = all.getSize();
	RankItem* items = new RankItem[n > 0 ? n : 1];
	for (int i = 0; i < n; i++) {
		items[i] = RankItem(all[i]->getId(), all[i]->getTotalUsageKWh());
	}
	MaxHeap<RankItem> heap;
	heap.buildHeap(items, n);
	delete[] items;
	for (int i = 0; i < k && !heap.isEmpty(); i++) {
		result.push_back(heap.extractMax());
	}
	return result;
}

// change the thres otherwise thorw an exception
void EnergyMindSystem::setThreshold(double threshold) {
	analyzer.setThreshold(threshold);
}

// Rooms at or above the threshold in the window [t1, t2], most overloaded first.
DynamicArray<int> EnergyMindSystem::detectHighUsage(long t1, long t2) {
	DynamicArray<EnergyReading> window;
	readings.rangeQuery(t1, t2, window);
	analyzer.computeRoomLoads(rooms, window, *this, t1, t2);
	return analyzer.detectHighUsageAreas(rooms);
}

// run the recommendation and keep the result
const DynamicArray<Recommendation>& EnergyMindSystem::recommendLoadDistribution(long t1, long t2) {
	recommendations = analyzer.generateRecommendations(rooms, network, readings, *this, t1, t2);
	return recommendations;
}

void EnergyMindSystem::generateReport(long t1, long t2) {
	double windowTotal = 0.0;
	DynamicArray<EnergyReading> windowReadings = usageInRange(t1, t2, windowTotal);

	double allTotal = 0.0;
	DynamicArray<Device*> all;
	deviceIndex.inorder(all);
	for (int i = 0; i < all.getSize(); i++) {
		allTotal += all[i]->getTotalUsageKWh();
	}

	// Refresh the room loads first, so the table shows the state
	DynamicArray<int> overloaded = detectHighUsage(t1, t2);

	cout << fixed << setprecision(2);
	cout << "\nENERGY MIND REPORT \n";
	cout << "Analysis window : hour " << t1 << " to " << t2 << "\n";
	cout << "Devices / rooms : " << devices.getSize() << " / " << rooms.getSize() << "\n";
	cout << "Total usage     : " << allTotal << " kWh (all time), "
		<< windowTotal << " kWh in the window (" << windowReadings.getSize() << " readings)\n";

	cout << "\n-- Rooms (peak hourly load in the window) --\n";
	cout << left << setw(12) << "Room" << right << setw(10) << "Peak kW" << setw(12) << "Capacity kW"
		<< setw(10) << "Util %" << "  Status\n";
	for (int i = 0; i < rooms.getSize(); i++) {
		const Room& r = rooms[i];
		bool over = r.isOverloaded(analyzer.getThreshold());
		cout << left << setw(12) << r.getName() << right << setw(10) << r.getPeakLoadKW()
			<< setw(12) << r.getCapacityKW() << setw(10) << r.utilization() * 100
			<< "  " << (over ? "OVERLOADED" : "OK") << "\n";
	}

	cout << "\nTop consumers (all time)\n";
	DynamicArray<RankItem> top = getTopConsumers(3);
	if (top.isEmpty()) {
		cout << "No devices.\n";
	}
	for (int i = 0; i < top.getSize(); i++) {
		Device* d = findDevice(top[i].id);
		cout << i + 1 << ". " << (d ? d->getName() : "?") << " - " << top[i].value << " kWh\n";
	}

	cout << "\nRecommendations\n";
	const DynamicArray<Recommendation>& recs = recommendLoadDistribution(t1, t2);
	if (recs.isEmpty()) {
		cout << "System balanced: no action needed.\n";
	}
	for (int i = 0; i < recs.getSize(); i++) {
		cout << i + 1 << ". " << recs[i].describe() << "\n";
	}
}