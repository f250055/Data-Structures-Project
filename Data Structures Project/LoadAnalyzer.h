#pragma once
#include <string>
#include <iostream>
#include "DynamicArray.h"
#include "MaxHeap.h"
#include "AVL.h"
#include "Graph.h"
#include "Room.h"
#include "Device.h"
#include "EnergyReading.h"
#include "Recommendation.h"
using namespace std;

// The analyzer needs "device by ID" but must not depend on how EnergyMindSystem stores
// devices. EnergyMindSystem implements this tiny interface (e.g. by searching its hash table).
class DeviceLookup {
public:
	virtual ~DeviceLookup() {}
	virtual Device* findDevice(int id) const = 0;     // nullptr if the ID is unknown
};

// One entry of a max-heap: an ID (device or room) and the value it is ranked by
// (usage in kW for devices, utilization for rooms).
struct RankItem {
	int id;
	double value;
	RankItem(int id = -1, double value = 0.0) : id(id), value(value) {}
	bool operator>(const RankItem& other) const { return value > other.value; }
};
inline ostream& operator<<(ostream& out, const RankItem& r) {
	return out << "(" << r.id << ", " << r.value << ")";
}

// Rule-based decision engine (Section 8.4 of the project document).
// Room ids must be 0..n-1 and equal to the room's index in the rooms array and to its
// graph node number.
class LoadAnalyzer {
private:
	double highUsageThreshold;                  // utilization limit, default 0.85
	DynamicArray<int> peakHours;                // hours of day treated as peak, default 17..22
	DynamicArray<EnergyReading> windowReadings; // readings of the last analysed window
	DynamicArray<long> roomPeakTs;              // roomPeakTs[roomId] = hour in which that room peaked

	bool isPeakHour(int hour) const;
	static string slotToString(int hour);       // 6 -> "06:00"

public:
	LoadAnalyzer(double threshold = 0.85);

	double getThreshold() const;
	void setThreshold(double threshold);        // must be in (0, 1]
	void setPeakHours(int fromHour, int toHour);// inclusive, 0..23

	// Sets every room's peakLoadKW = the highest hourly total of the room inside [t1, t2]
	// ("peak" load in kW; one reading is kWh in one hour = average kW). Readings outside the
	// window or of unknown devices are ignored. O(k + R * (t2 - t1 + 1))
	void computeRoomLoads(DynamicArray<Room>& rooms, const DynamicArray<EnergyReading>& readings,
		const DeviceLookup& devices, long t1, long t2);

	// IDs of rooms with utilization >= threshold, most overloaded first (max-heap). O(R log R)
	DynamicArray<int> detectHighUsageAreas(const DynamicArray<Room>& rooms) const;

	// Max-heap of the room's devices keyed by their kW in the room's peak hour (built with
	// buildHeap). Call after computeRoomLoads. O(d)
	MaxHeap<RankItem> rankDevices(const Room& room, const DeviceLookup& devices) const;

	// BFS from fromRoomId over links with capacity >= loadKW; first room that can take loadKW
	// and still stays under the threshold. Returns -1 if there is none. O(V + E)
	int findTargetRoom(const DynamicArray<Room>& rooms, const Graph& network,
		int fromRoomId, double loadKW) const;

	// Hour of day (0..23, not a peak hour) with the lowest total load; -1 if every hour is
	// a peak hour. Ties go to the earliest hour. O(k + 24)
	int findOffPeakSlot(const DynamicArray<EnergyReading>& readings) const;

	// kW removed from the room's peak by taking loadKW away (never more than the peak). O(1)
	double estimateSavings(const Room& room, double loadKW) const;

	// Full algorithm. Reads the window [t1, t2] from the AVL tree, recomputes the room loads,
	// then recommends moves / time shifts until each overloaded room is under the threshold.
	// Room loads are UPDATED to the state after the advice, so call computeRoomLoads (or this
	// function) again for a fresh analysis. Devices are never modified.
	DynamicArray<Recommendation> generateRecommendations(DynamicArray<Room>& rooms,
		const Graph& network, const AVL<long, EnergyReading>& readings,
		const DeviceLookup& devices, long t1, long t2);
};
