#pragma once
#include<string>
using namespace std;

class Device {
private:
	int id;
	string name;
	int roomId;
	double maxpower;
	int priority;
	bool isShiftable;
	double totalUsage;

public:
	Device();
	Device(int id, const string& name, int roomId, double maxpower, int priority, bool isShiftable);

	int getId() const;
	string getName() const;
	int getRoomId() const;
	double getRatedPowerKW() const;
	int getPriority() const;
	bool getIsShiftable() const;
	double getTotalUsageKWh() const;
	friend ostream& operator<<(ostream& out, const Device& d);

	void setRoomId(int roomId);
	void updateUsage(double kWh);
	string toString() const;
};