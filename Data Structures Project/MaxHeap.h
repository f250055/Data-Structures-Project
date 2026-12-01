#pragma once
#include"DynamicArray.h"
#include<algorithm>
#include<iostream>
#include<stdexcept>
using namespace std;

template<typename T>
class MaxHeap {
private:
	DynamicArray<T> data;   // 1-indexed, data[0] is a random value

	int parent(int i) const { 
		return i / 2; 
	}
	int left(int i) const { 
		return 2 * i; 
	}
	int right(int i) const { 
		return 2 * i + 1; 
	}

	void heapifyUp(int i) {
		while (i > 1 && data[i] > data[parent(i)]) {
			swap(data[i], data[parent(i)]);
			i = parent(i);
		}
	}

	void heapifyDown(int i) {
		int n = data.getSize() - 1;
		while (left(i) <= n) {
			int child = left(i);
			if (right(i) <= n && data[right(i)] > data[left(i)]) {
				child = right(i);
			}
			if (data[child] > data[i]) {
				swap(data[child], data[i]);
				i = child;
			}
			else {
				break;
			}
		}
	}

public:
	MaxHeap() {
		data.push_back(T());   // Max heap is 1 indexed 
	}

	void insert(T value) {
		data.push_back(value);
		heapifyUp(data.getSize() - 1);
	}

	void buildHeap(const T* a, int n) {
		data = DynamicArray<T>();
		data.push_back(T());
		for (int i = 0; i < n; i++) {
			data.push_back(a[i]);
		}
		for (int i = n / 2; i >= 1; i--) {
			heapifyDown(i);
		}
	}

	T peek() const {
		if (isEmpty()) {
			throw out_of_range("Heap is empty");
		}
		return data[1];
	}

	T extractMax() {
		if (isEmpty()) {
			throw out_of_range("Heap is empty");
		}
		T maxValue = data[1];
		data[1] = data[data.getSize() - 1];
		data.pop_back();
		if (!isEmpty()) {
			heapifyDown(1);
		}
		return maxValue;
	}

	bool isEmpty() const {
		return data.getSize() == 1;
	}

	int getSize() const {
		return data.getSize() - 1;
	}

	void display() const {
		for (int i = 1; i < data.getSize(); i++) {
			cout << data[i] << " ";
		}
		cout << endl;
	}
};