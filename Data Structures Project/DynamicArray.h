#pragma once
#include<stdexcept>
using namespace std;
template <typename T>
class DynamicArray {
private:
	int size;
	int capacity;
	T* arr;
	void resize() {
		int newCapacity = capacity * 2;
		T* bigger = new T[newCapacity];
		for (int i = 0;i < capacity;i++) {
			bigger[i] = arr[i];
		}
		delete[] arr;
		arr = bigger;
		capacity = newCapacity;
	}
public:
	DynamicArray() {
		arr = new T[5];
		capacity = 5;
		size = 0;
	}
	// Deep Copy Handled 
	DynamicArray(const DynamicArray& other) {
		size = other.size;
		capacity = other.capacity;
		arr = new T[capacity];
		for (int i = 0; i < size; i++) {
			arr[i] = other.arr[i];
		}
	}

	DynamicArray& operator=(const DynamicArray& other) {
		if (this == &other) {
			return *this;
		}
		T* fresh = new T[other.capacity];
		for (int i = 0; i < other.size; i++) {
			fresh[i] = other.arr[i];
		}
		delete[] arr; // delete the old one 
		arr = fresh;
		size = other.size;
		capacity = other.capacity;
		return *this;
	}
	~DynamicArray() {
		delete[] arr;
	}
	void push_back(T value) {
		if (size == capacity) {
			resize();
		}
		arr[size++] = value;
	}
	T get (int i) const{
		if (i<0 || i>=size) {
			throw out_of_range("Get index is out of Range (Dynamic Array)");
		}
		else {
			return arr[i];
		}
	}
	int getSize() const{
		return this->size;
	}
	bool isEmpty() const{
		return size == 0;
	}
};