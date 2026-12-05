#pragma once
#include <string>
#include "DynamicArray.h"
#include "HashTable.h"
#include "BST.h"
#include "AVL.h"
#include "MaxHeap.h"
#include "Graph.h"
#include "Room.h"
#include "Device.h"
#include "EnergyReading.h"
#include "Recommendation.h"
#include "LoadAnalyzer.h"
using namespace std;

class EnergyMindSystem : public DeviceLookup {
private:
	DynamicArray<Room> rooms;                          // room id
	HashTable<int, Device*> devices;                   // device by ID
	BST<string, Device*> deviceIndex;                  // device by name
	AVL<long, EnergyReading> readings;                 // readings by timestamp
	Graph network;                                     // room network
	DynamicArray<Recommendation> recommendations;      // latest analysis result
	LoadAnalyzer analyzer;                             // decision engine

public:
	EnergyMindSystem();
	~EnergyMindSystem();
	EnergyMindSystem(const EnergyMindSystem&) = delete;
	EnergyMindSystem& operator=(const EnergyMindSystem&) = delete;

	bool addRoom(int id, const string& name, double capacityKW);
	bool connectRooms(int roomA, int roomB, double linkCapacity);
	int getRoomCount() const;
	const DynamicArray<Room>& getRooms() const;

	// Device classes
	bool addDevice(const Device& d);                   // false: duplicate ID or name, or room missing
	bool removeDevice(int id);                         // hash table + BST + room list; f
	Device* findDevice(int id) const override;         // O(1); nullptr if not found
	Device* findDeviceByName(const string& name);      // BST search; nullptr if not found
	DynamicArray<Device*> listDevicesSorted() const;   // alphabetical by name
	int getDeviceCount() const;

	// readings
	bool recordReading(int deviceId, long timestamp, double kWh);  // false if kWh < 0, timestamp < 0 or device unknown
	int simulateReadings(int hours);                   // returns how many readings were generated
	DynamicArray<EnergyReading> usageInRange(long t1, long t2, double& totalKWh) const;

	// top consumers
	DynamicArray<RankItem> getTopConsumers(int k);

	//analysis
	void setThreshold(double threshold);
	DynamicArray<int> detectHighUsage(long t1, long t2);    // overloaded room IDs
	const DynamicArray<Recommendation>& recommendLoadDistribution(long t1, long t2);

	// console report
	void generateReport(long t1, long t2);
};