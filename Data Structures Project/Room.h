#pragma once
#include<string>
#include"DynamicArray.h"
using namespace std;

class Room {
private:
	int id;
	string name;
	double capacityKW;
	double peakLoadKW;
	DynamicArray<int> deviceIds;

public:
	Room();
	Room(int id, const string& name, double capacityKW);

	int getId() const;
	string getName() const;
	double getCapacityKW() const;
	double getPeakLoadKW() const;
	int getDeviceCount() const;
	int getDeviceId(int index) const;

	void addDevice(int deviceId);
	bool removeDevice(int deviceId);

	void setPeakLoad(double kW);
	void addLoad(double kW);
	void removeLoad(double kW);
	double utilization() const;
	bool isOverloaded(double threshold) const;
};