#include "EnergyReading.h"

EnergyReading::EnergyReading(){
	this->deviceId = -1;
	this->timestamp = -1;
	this->consumptionKWH = -1;
}

EnergyReading::EnergyReading(int deviceId, long int timestamp, double consumptionKWH){
	this->deviceId = deviceId;
	this->timestamp = timestamp;
	this->consumptionKWH = consumptionKWH;
}

void EnergyReading::setDeviceId(int deviceId){
	this->deviceId = deviceId;
}

void EnergyReading::setTimeStamp(long int timestamp){
	this->timestamp = timestamp;
}

int EnergyReading::getDeviceId() const{
	return deviceId;
}

long int EnergyReading::getTimestamp() const{
	return timestamp;
}
double EnergyReading::getConsumption() const {
	return consumptionKWH;
}