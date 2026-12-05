#include "Recommendation.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

Recommendation::Recommendation()
	: deviceId(-1), deviceName(""), action("MOVE_ROOM"), suggestedSlot(""),
	fromRoomId(-1), fromRoomName(""), toRoomId(-1), toRoomName(""),
	loadKW(0.0), estimatedSavingKWh(0.0), newUtilization(0.0) {
}

Recommendation::Recommendation(int deviceId, const string& deviceName, const string& action,
	const string& suggestedSlot, int fromRoomId, const string& fromRoomName,
	int toRoomId, const string& toRoomName, double loadKW,
	double estimatedSavingKWh, double newUtilization) {
	if (action != "MOVE_ROOM" && action != "SHIFT_TIME") {
		throw invalid_argument("Recommendation action must be MOVE_ROOM or SHIFT_TIME");
	}
	if (loadKW < 0 || estimatedSavingKWh < 0 || newUtilization < 0) {
		throw invalid_argument("Recommendation values cannot be negative");
	}
	this->deviceId = deviceId;
	this->deviceName = deviceName;
	this->action = action;
	this->suggestedSlot = suggestedSlot;
	this->fromRoomId = fromRoomId;
	this->fromRoomName = fromRoomName;
	this->toRoomId = toRoomId;
	this->toRoomName = toRoomName;
	this->loadKW = loadKW;
	this->estimatedSavingKWh = estimatedSavingKWh;
	this->newUtilization = newUtilization;
}

int Recommendation::getDeviceId() const { return deviceId; }
string Recommendation::getDeviceName() const { return deviceName; }
string Recommendation::getAction() const { return action; }
string Recommendation::getSuggestedSlot() const { return suggestedSlot; }
int Recommendation::getFromRoomId() const { return fromRoomId; }
string Recommendation::getFromRoomName() const { return fromRoomName; }
int Recommendation::getToRoomId() const { return toRoomId; }
string Recommendation::getToRoomName() const { return toRoomName; }
double Recommendation::getLoadKW() const { return loadKW; }
double Recommendation::getEstimatedSavingKWh() const { return estimatedSavingKWh; }
double Recommendation::getNewUtilization() const { return newUtilization; }

string Recommendation::describe() const {
	ostringstream out;
	out << fixed << setprecision(1);
	if (action == "MOVE_ROOM") {
		out << "MOVE " << deviceName << " (" << loadKW << " kW) from " << fromRoomName
			<< " to " << toRoomName;
	}
	else {
		out << "SHIFT " << deviceName << " (" << loadKW << " kW) from " << fromRoomName
			<< " to " << suggestedSlot;
	}
	out << " | saving: " << estimatedSavingKWh << " kW | " << fromRoomName << " now "
		<< setprecision(0) << newUtilization * 100 << "%";
	return out.str();
}
