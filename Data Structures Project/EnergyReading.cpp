#include "EnergyReading.h"
#include<iomanip>
#include<sstream>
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
string EnergyReading::toString() const {
	ostringstream out;
	out << "Hour " << timestamp << " , Device " << deviceId
		<< " , " << fixed << setprecision(2) << consumptionKWH << " kWh";
	return out.str();
}