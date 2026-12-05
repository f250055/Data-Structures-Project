#include "Console.h"
#include <iostream>
using namespace std;

int Console::readInt(const string& prompt) {
	int value;
	cout << prompt;
	while (!(cin >> value)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid number, try again: ";
	}
	cin.ignore(1000, '\n');
	return value;
}

double Console::readDouble(const string& prompt) {
	double value;
	cout << prompt;
	while (!(cin >> value)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid number, try again: ";
	}
	cin.ignore(1000, '\n');
	return value;
}

string Console::readText(const string& prompt) {
	string text;
	cout << prompt;
	getline(cin, text);
	return text;
}

void Console::showMenu() {
	cout << "\nENERGY MIND SYSTEM\n";
	cout << " 1. Load sample data\n";
	cout << " 2. Add room\n";
	cout << " 3. Connect rooms\n";
	cout << " 4. Add device\n";
	cout << " 5. Remove device\n";
	cout << " 6. List devices\n";
	cout << " 7. Record a reading\n";
	cout << " 8. Simulate readings\n";
	cout << " 9. Top consumers\n";
	cout << "10. Set threshold\n";
	cout << "11. Detect high usage rooms\n";
	cout << "12. Full report + recommendations\n";
	cout << " 0. Exit\n";
}

void Console::loadSampleData() {
	if (system.getRoomCount() > 0) {
		cout << "Data already exists, sample data not loaded.\n";
		return;
	}
	system.addRoom(0, "Kitchen", 3.0);
	system.addRoom(1, "Bedroom", 2.5);
	system.addRoom(2, "Living", 4.0);
	system.addRoom(3, "Garage", 5.0);
	system.connectRooms(0, 2, 3.0);
	system.connectRooms(1, 2, 3.0);
	system.connectRooms(2, 3, 4.0);

	system.addDevice(Device(1, "Fridge", 0, 0.5, 1, false));
	system.addDevice(Device(2, "Oven", 0, 2.5, 3, true));
	system.addDevice(Device(3, "Heater", 1, 2.0, 2, true));
	system.addDevice(Device(4, "Television", 2, 0.8, 3, false));
	system.addDevice(Device(5, "WashingMachine", 2, 2.2, 3, true));
	system.addDevice(Device(6, "AC", 1, 1.8, 2, false));
	system.addDevice(Device(7, "CarCharger", 3, 3.0, 3, true));
	cout << "Sample data loaded: 4 rooms, 7 devices.\n";
}

void Console::addRoom() {
	int expected = system.getRoomCount();
	int id = readInt("Room ID (must be " + to_string(expected) + "): ");
	if (id != expected) {
		cout << "Room ID must be " << expected << ".\n";
		return;
	}
	string name = readText("Room name: ");
	if (name.empty()) {
		cout << "Name cannot be empty.\n";
		return;
	}
	double cap = readDouble("Capacity (kW): ");
	if (cap <= 0) {
		cout << "Capacity must be greater than 0.\n";
		return;
	}
	if (system.addRoom(id, name, cap)) {
		cout << "Room added.\n";
	}
	else {
		cout << "Could not add room.\n";
	}
}

void Console::connectRooms() {
	int n = system.getRoomCount();
	if (n < 2) {
		cout << "You need at least 2 rooms first.\n";
		return;
	}
	int a = readInt("First room ID: ");
	if (a < 0 || a >= n) {
		cout << "This room does not exist.\n";
		return;
	}
	int b = readInt("Second room ID: ");
	if (b < 0 || b >= n) {
		cout << "This room does not exist.\n";
		return;
	}
	if (a == b) {
		cout << "A room cannot be connected to itself.\n";
		return;
	}
	double cap = readDouble("Link capacity (kW): ");
	if (cap <= 0) {
		cout << "Capacity must be greater than 0.\n";
		return;
	}
	if (system.connectRooms(a, b, cap)) {
		cout << "Rooms connected.\n";
	}
	else {
		cout << "Could not connect rooms.\n";
	}
}

void Console::addDevice() {
	if (system.getRoomCount() == 0) {
		cout << "Add a room first.\n";
		return;
	}
	int id = readInt("Device ID: ");
	if (system.findDevice(id) != nullptr) {
		cout << "A device with this ID already exists.\n";
		return;
	}
	string name = readText("Device name: ");
	if (name.empty()) {
		cout << "Name cannot be empty.\n";
		return;
	}
	if (system.findDeviceByName(name) != nullptr) {
		cout << "A device with this name already exists.\n";
		return;
	}
	int room = readInt("Room ID: ");
	if (room < 0 || room >= system.getRoomCount()) {
		cout << "This room does not exist.\n";
		return;
	}
	double power = readDouble("Rated power (kW): ");
	if (power < 0) {
		cout << "Rated power cannot be negative.\n";
		return;
	}
	int priority = readInt("Priority (1 = critical, 2 = normal, 3 = low): ");
	if (priority < 1 || priority > 3) {
		cout << "Priority must be 1, 2 or 3.\n";
		return;
	}
	int shiftable = readInt("Shiftable? (1 = yes, any other integer key for no): ");
	try {
		if (system.addDevice(Device(id, name, room, power, priority, shiftable == 1))) {
			cout << "Device added.\n";
		}
		else {
			cout << "Could not add device\n";
		}
	}
	catch (const exception& e) {
		cout << "Invalid device: " << e.what() << "\n";
	}
}

void Console::removeDevice() {
	if (system.getDeviceCount() == 0) {
		cout << "No devices.\n";
		return;
	}
	int id = readInt("Device ID to remove: ");
	if (system.removeDevice(id)) {
		cout << "Device removed.\n";
	}
	else {
		cout << "Device not found.\n";
	}
}

void Console::listDevices() {
	DynamicArray<Device*> list = system.listDevicesSorted();
	if (list.isEmpty()) {
		cout << "No devices.\n";
		return;
	}
	for (int i = 0; i < list.getSize(); i++) {
		cout << *list[i] << "\n";
	}
}

void Console::recordReading() {
	if (system.getDeviceCount() == 0) {
		cout << "No devices yet. Add a device first.\n";
		return;
	}
	int id = readInt("Device ID: ");
	if (system.findDevice(id) == nullptr) {
		cout << "Device not found.\n";
		return;
	}
	int hour = readInt("Hour (timestamp): ");
	if (hour < 0) {
		cout << "Hour cannot be negative.\n";
		return;
	}
	double kwh = readDouble("Consumption (kWh): ");
	if (kwh < 0) {
		cout << "Consumption cannot be negative.\n";
		return;
	}
	if (system.recordReading(id, hour, kwh)) {
		cout << "Reading recorded.\n";
	}
	else {
		cout << "Could not record reading.\n";
	}
}

void Console::simulateReadings() {
	if (system.getDeviceCount() == 0) {
		cout << "No devices yet. Add a device first.\n";
		return;
	}
	int hours = readInt("How many hours to simulate (e.g. 24): ");
	if (hours <= 0) {
		cout << "Hours must be greater than 0.\n";
		return;
	}
	if (hours > 100000) {
		cout << "Too many hours (maximum is 100000).\n";
		return;
	}
	int count = system.simulateReadings(hours);
	cout << count << " readings generated.\n";
}

void Console::showTopConsumers() {
	if (system.getDeviceCount() == 0) {
		cout << "No devices.\n";
		return;
	}
	int k = readInt("How many top devices: ");
	if (k <= 0) {
		cout << "Enter a number greater than 0.\n";
		return;
	}
	DynamicArray<RankItem> top = system.getTopConsumers(k);
	for (int i = 0; i < top.getSize(); i++) {
		Device* d = system.findDevice(top[i].id);
		cout << i + 1 << ". " << (d ? d->getName() : "?") << " - " << top[i].value << " kWh\n";
	}
}

void Console::setThreshold() {
	double t = readDouble("New threshold (0 to 1, e.g. 0.85): ");
	if (t <= 0 || t > 1) {
		cout << "Threshold must be greater than 0 and at most 1.\n";
		return;
	}
	try {
		system.setThreshold(t);
		cout << "Threshold updated.\n";
	}
	catch (const exception& e) {
		cout << "Invalid threshold: " << e.what() << "\n";
	}
}

void Console::detectHighUsage() {
	if (system.getRoomCount() == 0) {
		cout << "No rooms yet.\n";
		return;
	}
	int t1 = readInt("Window start hour: ");
	if (t1 < 0) {
		cout << "Start hour cannot be negative.\n";
		return;
	}
	int t2 = readInt("Window end hour: ");
	if (t2 < t1) {
		cout << "End hour cannot be before the start hour.\n";
		return;
	}
	if ((long)t2 - t1 + 1 > 100000) {
		cout << "Window is too long (maximum is 100000 hours).\n";
		return;
	}
	try {
		DynamicArray<int> rooms = system.detectHighUsage(t1, t2);
		if (rooms.isEmpty()) {
			cout << "No overloaded rooms.\n";
			return;
		}
		cout << "Overloaded rooms :\n";
		for (int i = 0; i < rooms.getSize(); i++) {
			cout << " - " << system.getRooms()[rooms[i]].getName() << "\n";
		}
	}
	catch (const exception& e) {
		cout << "Error: " << e.what() << "\n";
	}
}

void Console::showReport() {
	if (system.getRoomCount() == 0) {
		cout << "No rooms yet.\n";
		return;
	}
	int t1 = readInt("Window start hour: ");
	if (t1 < 0) {
		cout << "Start hour cannot be negative.\n";
		return;
	}
	int t2 = readInt("Window end hour: ");
	if (t2 < t1) {
		cout << "End hour cannot be before the start hour.\n";
		return;
	}
	if ((long)t2 - t1 + 1 > 100000) {
		cout << "Window is too long (maximum is 100000 hours).\n";
		return;
	}
	try {
		system.generateReport(t1, t2);
	}
	catch (const exception& e) {
		cout << "Error: " << e.what() << "\n";
	}
}

void Console::run() {
	int choice = -1;
	while (choice != 0) {
		showMenu();
		choice = readInt("Choice: ");
		switch (choice) {
		case 1:
			loadSampleData();
			break;
		case 2:
			addRoom();
			break;
		case 3:
			connectRooms();
			break;
		case 4:
			addDevice();
			break;
		case 5:
			removeDevice();
			break;
		case 6:
			listDevices();
			break;
		case 7:
			recordReading();
			break;
		case 8:
			simulateReadings();
			break;
		case 9:
			showTopConsumers();
			break;
		case 10:
			setThreshold();
			break;
		case 11:
			detectHighUsage();
			break;
		case 12:
			showReport();
			break;
		case 0:
			cout << "Thanks for using our system \n";
			break;
		default:
			cout << "Invalid choice.\n";
		}
	}
}