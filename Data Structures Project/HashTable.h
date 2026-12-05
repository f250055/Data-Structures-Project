#pragma once
#include<iostream>
#include<string>
using namespace std;

template <typename T>
class HashTable {
private:
	struct Node {
		T value;
		Node* next;
		Node(const T& v, Node* n) : value(v), next(n) {}
	};
	Node** table;
	int capacity;
	int size;

	static unsigned long long prehash(int v) {
		return (unsigned long long)v;     // negatives values are also wrapped 
	}
	static unsigned long long prehash(const string& v) {
		unsigned long long h = 0;
		for (char c : v) {
			h = h * 31 + c;
		}
		return h;
	}


	int hash(const T& value) const {
		return (int)(prehash(value) % capacity);
	}

	// Deletes every node, leaves the table array allocated and empty
	
	void clear() {
		for (int i = 0; i < capacity; i++) {
			Node* cur = table[i];
			while (cur != nullptr) {
				Node* nxt = cur->next;
				delete cur;
				cur = nxt;
			}
			table[i] = nullptr;
		}
		size = 0;
	}

	// Copies all nodes of other into the table the object called
	void copyFrom(const HashTable& other) {
		for (int i = 0; i < other.capacity; i++) {
			for (Node* cur = other.table[i]; cur != nullptr; cur = cur->next) {
				table[i] = new Node(cur->value, table[i]);
			}
		}
		size = other.size;
	}

public:
	HashTable(int cap = 30) {
		if (cap <= 0) 
			cap = 30;
		capacity = cap;
		size = 0;
		table = new Node * [capacity];
		for (int i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
	}

	// Deep Copy 
	HashTable(const HashTable& other) {
		capacity = other.capacity;
		size = 0;
		table = new Node * [capacity];
		for (int i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
		copyFrom(other);
	}

	HashTable& operator=(const HashTable& other) {
		if (this == &other) {
			return *this;
		}
		clear();
		delete[] table;
		capacity = other.capacity;
		table = new Node * [capacity];
		for (int i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
		copyFrom(other);
		return *this;
	}

	~HashTable() {
		clear();
		delete[] table;
	}

	// Returns false if an equal value is already stored
	bool insert(const T& value) {
		if (contains(value)) {
			return false;
		}
		int idx = hash(value);
		table[idx] = new Node(value, table[idx]);
		size++;
		return true;
	}

	bool contains(const T& value) const {
		for (Node* cur = table[hash(value)]; cur != nullptr; cur = cur->next) {
			if (cur->value == value) {
				return true;
			}
		}
		return false;
	}

	// Returns false if the value was not found

	bool remove(const T& value) {
		int idx = hash(value);
		Node* cur = table[idx];
		Node* prev = nullptr;
		while (cur != nullptr) {
			if (cur->value == value) {
				if (prev == nullptr) {
					table[idx] = cur->next;    // removing the head
				}
				else {
					prev->next = cur->next;
				}
				delete cur;
				size--;
				return true;
			}
			prev = cur;
			cur = cur->next;
		}
		return false;
	}

	int getSize() const {
		return size;
	}
	V* search(const K& key) {
		for (Node* cur = table[hash(key)]; cur != nullptr; cur = cur->next) {
			if (cur->key == key) {
				return &cur->value;
			}
		}
		return nullptr;
	}

	const V* search(const K& key) const {
		for (Node* cur = table[hash(key)]; cur != nullptr; cur = cur->next) {
			if (cur->key == key) {
				return &cur->value;
			}
		}
		return nullptr;
	}

	bool isEmpty() const {
		return size == 0;
	}

	double loadFactor() const {
		return (double)size / capacity;
	}

	void display() const {
		for (int i = 0; i < capacity; i++) {
			if (table[i] == nullptr) 
				continue;
			cout << "[" << i << "]";
			for (Node* cur = table[i]; cur != nullptr; cur = cur->next) {
				cout << " -> " << cur->value;
			}
			cout << endl;
		}
	}
};