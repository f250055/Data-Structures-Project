#pragma once
#include <string>
#include "EnergyMindSystem.h"
using namespace std;

// console for the EnergyMind system.
class Console {
private:
	EnergyMindSystem system;

	// input helpers like when i user enters an string instead of integer so the code wouldnot crash
	int readInt(const string& prompt);
	double readDouble(const string& prompt);
	string readText(const string& prompt);

	void showMenu();
	void loadSampleData();
	void addRoom();
	void connectRooms();
	void addDevice();
	void removeDevice();
	void listDevices();
	void recordReading();
	void simulateReadings();
	void showTopConsumers();
	void setThreshold();
	void detectHighUsage();
	void showReport();

public:
	void run();
};