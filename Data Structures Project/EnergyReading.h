#pragma once
#include<string>
using namespace std;
class EnergyReading {
private:
	int deviceId;
	long int timestamp;
	double consumptionKWH;
public:
	EnergyReading();

	EnergyReading(int deviceId, long int timestamp,double consumptionKWH);

	void setDeviceId(int devicdId);

	void setTimeStamp(long int timestamp);

	int getDeviceId() const ;

	long int getTimestamp() const;
	double getConsumption() const;
	string toString() const;
};