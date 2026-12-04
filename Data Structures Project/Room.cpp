#include "Room.h"
#include<stdexcept>

Room::Room() : id(-1), name(""), capacityKW(1.0), peakLoadKW(0.0) {
}

Room::Room(int id, const string& name, double capacityKW) {
	if (capacityKW <= 0) {
		throw invalid_argument("Room capacity must be positive");
	}
	this->id = id;
	this->name = name;
	this->capacityKW = capacityKW;
	this->peakLoadKW = 0.0;
}

int Room::getId() const { 
	return id; 
}
string Room::getName() const { 
	return name;
}
double Room::getCapacityKW() const { 
	return capacityKW;
}
double Room::getPeakLoadKW() const { 
	return peakLoadKW;
}
int Room::getDeviceCount() const { 
	return deviceIds.getSize(); 
}
int Room::getDeviceId(int index) const { 
	return deviceIds.get(index); 
}

void Room::addDevice(int deviceId) {
	deviceIds.push_back(deviceId);
}

bool Room::removeDevice(int deviceId) {
	for (int i = 0; i < deviceIds.getSize(); i++) {
		if (deviceIds.get(i) == deviceId) {
			deviceIds.deleteAt(i);
			return true;
		}
	}
	return false;
}

void Room::setPeakLoad(double kW) {
	peakLoadKW = kW;
}

void Room::addLoad(double kW) {
	peakLoadKW += kW;
}

void Room::removeLoad(double kW) {
	peakLoadKW -= kW;
	if (peakLoadKW < 0) {
		peakLoadKW = 0;
	}
}

double Room::utilization() const {
	return peakLoadKW / capacityKW;
}

bool Room::isOverloaded(double threshold) const {
	return utilization() >= threshold;
}