#pragma once
#include<iostream>
#include<string>
using namespace std;

// Hash table with separate chaining. Maps a key K to a value V.
template <typename K, typename V>
class HashTable {
private:
	struct Node {
		K key;
		V value;
		Node* next;
		Node(const K& k, const V& v, Node* n) : key(k), value(v), next(n) {}
	};
	Node** table;
	int capacity;
	int size;

	// Prehash: turn a key into a number
	static unsigned long long prehash(int k) {
		return (unsigned long long)k;
	}
	static unsigned long long prehash(const string& k) {
		unsigned long long h = 0;
		for (char c : k) {
			h = h * 31 + c;
		}
		return h;
	}

	// 
	int hash(const K& key) const {
		return (int)(prehash(key) % capacity);
	}

	// Deletes every node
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

	// copies from a table
	void copyFrom(const HashTable& other) {
		for (int i = 0; i < other.capacity; i++) {
			for (Node* cur = other.table[i]; cur != nullptr; cur = cur->next) {
				table[i] = new Node(cur->key, cur->value, table[i]);
			}
		}
		size = other.size;
	}

public:
	HashTable(int cap = 101) {
		if (cap <= 0) {
			cap = 101;
		}
		capacity = cap;
		size = 0;
		table = new Node * [capacity];
		for (int i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
	}
	// deep copy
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

	bool insert(const K& key, const V& value) {
		if (contains(key)) {
			return false;
		}
		int idx = hash(key);
		table[idx] = new Node(key, value, table[idx]);
		size++;
		return true;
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

	// True if the key exists
	bool contains(const K& key) const {
		return search(key) != nullptr;
	}

	// Remove the pair with this key. Returns false if the key was not found.
	bool remove(const K& key) {
		int idx = hash(key);
		Node* cur = table[idx];
		Node* prev = nullptr;
		while (cur != nullptr) {
			if (cur->key == key) {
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

	bool isEmpty() const {
		return size == 0;
	}

	double loadFactor() const {
		return (double)size / capacity;
	}

	void display() const {
		for (int i = 0; i < capacity; i++) {
			if (table[i] == nullptr) {
				continue;
			}
			cout << "[" << i << "]";
			for (Node* cur = table[i]; cur != nullptr; cur = cur->next) {
				cout << " -> " << cur->key;
			}
			cout << endl;
		}
	}
};