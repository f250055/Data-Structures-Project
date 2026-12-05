#include "LoadAnalyzer.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

LoadAnalyzer::LoadAnalyzer(double threshold) {
	setThreshold(threshold);
	for (int h = 17; h <= 22; h++) {
		peakHours.push_back(h);
	}
}

double LoadAnalyzer::getThreshold() const {
	return highUsageThreshold;
}

void LoadAnalyzer::setThreshold(double threshold) {
	if (threshold <= 0 || threshold > 1) {
		throw invalid_argument("Threshold must be in (0, 1]");
	}
	highUsageThreshold = threshold;
}

void LoadAnalyzer::setPeakHours(int fromHour, int toHour) {
	if (fromHour < 0 || toHour > 23 || fromHour > toHour) {
		throw invalid_argument("Peak hours must satisfy 0 <= from <= to <= 23");
	}
	peakHours = DynamicArray<int>();
	for (int h = fromHour; h <= toHour; h++) {
		peakHours.push_back(h);
	}
}

bool LoadAnalyzer::isPeakHour(int hour) const {
	for (int i = 0; i < peakHours.getSize(); i++) {
		if (peakHours[i] == hour) {
			return true;
		}
	}
	return false;
}

string LoadAnalyzer::slotToString(int hour) {
	ostringstream out;
	out << setw(2) << setfill('0') << hour << ":00";
	return out.str();
}

void LoadAnalyzer::computeRoomLoads(DynamicArray<Room>& rooms, const DynamicArray<EnergyReading>& readings,
	const DeviceLookup& devices, long t1, long t2) {
	if (t1 < 0 || t2 < t1) {
		throw invalid_argument("Analysis window must satisfy 0 <= t1 <= t2");
	}
	long span = t2 - t1 + 1;
	if (span > 100000) {
		throw invalid_argument("Analysis window is too long");
	}
	int n = rooms.getSize();
	for (int i = 0; i < n; i++) {
		if (rooms[i].getId() != i) {
			throw invalid_argument("Room ids must equal their index (0..n-1)");
		}
	}

	// hourly[r * span + (ts - t1)] = total kW of room r in hour ts
	DynamicArray<double> hourly;
	for (long i = 0; i < (long)n * span; i++) {
		hourly.push_back(0.0);
	}

	windowReadings = DynamicArray<EnergyReading>();
	for (int i = 0; i < readings.getSize(); i++) {
		const EnergyReading& r = readings[i];
		long ts = r.getTimestamp();
		if (ts < t1 || ts > t2) {
			continue;
		}
		Device* d = devices.findDevice(r.getDeviceId());
		if (d == nullptr || d->getRoomId() < 0 || d->getRoomId() >= n) {
			continue;
		}
		hourly[(long)d->getRoomId() * span + (ts - t1)] += r.getConsumption();
		windowReadings.push_back(r);
	}

	roomPeakTs = DynamicArray<long>();
	for (int r = 0; r < n; r++) {
		double best = 0.0;
		long bestTs = t1;
		for (long h = 0; h < span; h++) {
			double v = hourly[(long)r * span + h];
			if (v > best) {
				best = v;
				bestTs = t1 + h;
			}
		}
		rooms[r].setPeakLoad(best);
		roomPeakTs.push_back(bestTs);
	}
}

DynamicArray<int> LoadAnalyzer::detectHighUsageAreas(const DynamicArray<Room>& rooms) const {
	MaxHeap<RankItem> heap;
	for (int i = 0; i < rooms.getSize(); i++) {
		if (rooms[i].isOverloaded(highUsageThreshold)) {
			heap.insert(RankItem(rooms[i].getId(), rooms[i].utilization()));
		}
	}
	DynamicArray<int> result;
	while (!heap.isEmpty()) {
		result.push_back(heap.extractMax().id);
	}
	return result;
}

MaxHeap<RankItem> LoadAnalyzer::rankDevices(const Room& room, const DeviceLookup& devices) const {
	MaxHeap<RankItem> heap;
	int roomId = room.getId();
	if (roomId < 0 || roomId >= roomPeakTs.getSize()) {
		return heap;     // computeRoomLoads has not seen this room
	}
	long peakTs = roomPeakTs[roomId];
	int d = room.getDeviceCount();
	RankItem* items = new RankItem[d > 0 ? d : 1];
	int count = 0;
	for (int i = 0; i < d; i++) {
		int deviceId = room.getDeviceId(i);
		double usage = 0.0;
		for (int k = 0; k < windowReadings.getSize(); k++) {
			const EnergyReading& r = windowReadings[k];
			if (r.getTimestamp() == peakTs && r.getDeviceId() == deviceId) {
				usage += r.getConsumption();
			}
		}
		if (usage > 0.0 && devices.findDevice(deviceId) != nullptr) {
			items[count++] = RankItem(deviceId, usage);
		}
	}
	heap.buildHeap(items, count);
	delete[] items;
	return heap;
}

int LoadAnalyzer::findTargetRoom(const DynamicArray<Room>& rooms, const Graph& network,
	int fromRoomId, double loadKW) const {
	// Only links that can carry loadKW are used, so every hop on the path is wide enough.
	DynamicArray<int> order = network.bfsOrder(fromRoomId, loadKW);
	for (int i = 1; i < order.getSize(); i++) {          // order[0] is the room itself
		const Room& t = rooms[order[i]];
		double spare = t.getCapacityKW() - t.getPeakLoadKW();
		double after = (t.getPeakLoadKW() + loadKW) / t.getCapacityKW();
		if (spare + 1e-9 >= loadKW && after < highUsageThreshold) {
			return order[i];
		}
	}
	return -1;
}

int LoadAnalyzer::findOffPeakSlot(const DynamicArray<EnergyReading>& readings) const {
	double total[24];
	for (int h = 0; h < 24; h++) {
		total[h] = 0.0;
	}
	for (int i = 0; i < readings.getSize(); i++) {
		long ts = readings[i].getTimestamp();
		total[ts % 24] += readings[i].getConsumption();
	}
	int best = -1;
	for (int h = 0; h < 24; h++) {
		if (isPeakHour(h)) {
			continue;
		}
		if (best == -1 || total[h] < total[best]) {
			best = h;
		}
	}
	return best;
}

double LoadAnalyzer::estimateSavings(const Room& room, double loadKW) const {
	return loadKW < room.getPeakLoadKW() ? loadKW : room.getPeakLoadKW();
}

DynamicArray<Recommendation> LoadAnalyzer::generateRecommendations(DynamicArray<Room>& rooms,
	const Graph& network, const AVL<long, EnergyReading>& readings,
	const DeviceLookup& devices, long t1, long t2) {
	DynamicArray<Recommendation> result;

	DynamicArray<EnergyReading> window;
	readings.rangeQuery(t1, t2, window);
	computeRoomLoads(rooms, window, devices, t1, t2);

	DynamicArray<int> overloaded = detectHighUsageAreas(rooms);
	if (overloaded.isEmpty()) {
		return result;                                    // system balanced
	}

	DynamicArray<EnergyReading> all;
	readings.inorder(all);
	int slot = findOffPeakSlot(all);

	for (int i = 0; i < overloaded.getSize(); i++) {
		int roomId = overloaded[i];
		Room& from = rooms[roomId];
		MaxHeap<RankItem> heap = rankDevices(from, devices);

		while (!heap.isEmpty() && from.utilization() >= highUsageThreshold) {
			RankItem item = heap.extractMax();
			Device* d = devices.findDevice(item.id);
			if (d == nullptr || !d->getIsShiftable() || d->getPriority() <= 1) {
				continue;                                 // critical / fixed devices are never touched
			}
			double load = item.value;
			double saving = estimateSavings(from, load);
			int target = findTargetRoom(rooms, network, roomId, load);

			if (target >= 0) {
				from.removeLoad(load);
				rooms[target].addLoad(load);
				result.push_back(Recommendation(d->getId(), d->getName(), "MOVE_ROOM", "",
					roomId, from.getName(), target, rooms[target].getName(),
					load, saving, from.utilization()));
			}
			else if (slot >= 0) {
				from.removeLoad(load);
				result.push_back(Recommendation(d->getId(), d->getName(), "SHIFT_TIME",
					slotToString(slot), roomId, from.getName(), -1, "",
					load, saving, from.utilization()));
			}
		}
	}
	return result;
}
