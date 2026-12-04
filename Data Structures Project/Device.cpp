#include "Device.h"
#include<stdexcept>
#include<sstream>
#include<iomanip>

Device::Device()
	: id(0), name(""), roomId(0), maxpower(0.0),
	priority(2), isShiftable(false), totalUsage(0.0) {
}

Device::Device(int id, const string& name, int roomId, double maxpower, int priority, bool isShiftable) {
	if (priority < 1 || priority > 3) {
		throw invalid_argument("Priority must be 1, 2 or 3");
	}
	if (maxpower < 0) {
		throw invalid_argument("Rated power cannot be negative");
	}
	this->id = id;
	this->name = name;
	this->roomId = roomId;
	this->maxpower = maxpower;
	this->priority = priority;
	this->isShiftable = isShiftable;
	this->totalUsage = 0.0;
}

int Device::getId() const { 
	return id; 
}
string Device::getName() const { 
	return name; 
}
int Device::getRoomId() const { 
	return roomId; 
}
double Device::getRatedPowerKW() const { 
	return maxpower; 
}
int Device::getPriority() const { 
	return priority; 
}
bool Device::getIsShiftable() const { 
	return isShiftable; 
}
double Device::getTotalUsageKWh() const { 
	return totalUsage; 
}

void Device::setRoomId(int roomId) {
	this->roomId = roomId;
}

void Device::updateUsage(double kWh) {
	if (kWh < 0) {
		throw invalid_argument("Usage cannot be negative");
	}
	totalUsage += kWh;
}

string Device::toString() const {
	ostringstream out;
	out << "[" << id << "] " << name
		<< " , Room " << roomId
		<< " , " << fixed << setprecision(1) << maxpower << " kW"
		<< " , P" << priority
		<< " , " << (isShiftable ? "shiftable" : "fixed")
		<< " , " << setprecision(2) << totalUsage << " kWh";
	return out.str();
}
ostream& operator<<(ostream& out, const Device& d) {
	out << d.toString();
	return out;
}