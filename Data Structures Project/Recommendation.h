#pragma once
#include<iostream>
#include <string>
using namespace std;

// One piece of advice produced by LoadAnalyzer.
// action is "MOVE_ROOM" (device goes to another room) or "SHIFT_TIME" (device runs at another hour).
class Recommendation {
private:
	int deviceId;
	string deviceName;
	string action;
	string suggestedSlot;        // e.g. "06:00" (SHIFT_TIME only, "" otherwise)
	int fromRoomId;
	string fromRoomName;
	int toRoomId;                // -1 for SHIFT_TIME
	string toRoomName;
	double loadKW;               // the device's peak load in the analysis window
	double estimatedSavingKWh;   // peak load removed from the overloaded room
	double newUtilization;       // fromRoom utilization after the change (0..1)

public:
	Recommendation();
	Recommendation(int deviceId, const string& deviceName, const string& action,
		const string& suggestedSlot, int fromRoomId, const string& fromRoomName,
		int toRoomId, const string& toRoomName, double loadKW,
		double estimatedSavingKWh, double newUtilization);

	int getDeviceId() const;
	string getDeviceName() const;
	string getAction() const;
	string getSuggestedSlot() const;
	int getFromRoomId() const;
	string getFromRoomName() const;
	int getToRoomId() const;
	string getToRoomName() const;
	double getLoadKW() const;
	double getEstimatedSavingKWh() const;
	double getNewUtilization() const;

	// Readable one-line summary. O(1)
	string describe() const;
};
