#pragma once
#include "DynamicArray.h"

// One node: a timestamp (key) and ALL readings that share that timestamp.
template <typename T, typename V>
class AVLNode {
public:
	AVLNode<T, V>* left;
	AVLNode<T, V>* right;
	int height;
	DynamicArray<V> items;
	T timestamp;
	AVLNode(const T& timestamp, const V& value) {
		this->timestamp = timestamp;
		this->height = 1;
		this->items.push_back(value);
		this->left = nullptr;
		this->right = nullptr;
	}
};

//balanced tree to store the timestamps 
template <typename T, typename V>
class AVL {
private:
	AVLNode<T, V>* root;
	int count;   // number of distinct timestamps

	int height(AVLNode<T, V>* node) const {
		return node == nullptr ? 0 : node->height;
	}
	void updateHeight(AVLNode<T, V>* node) {
		int l = height(node->left);
		int r = height(node->right);
		node->height = (l > r ? l : r) + 1;
	}
	
	int balanceFactor(AVLNode<T, V>* node) const {
		return node == nullptr ? 0 : height(node->left) - height(node->right);
	}

	AVLNode<T, V>* rotateRight(AVLNode<T, V>* y) {
		AVLNode<T, V>* x = y->left;
		AVLNode<T, V>* middle = x->right;
		x->right = y;
		y->left = middle;
		updateHeight(y);   // y is lower now, so update it first
		updateHeight(x);
		return x;          // x is the new root of this subtree
	}

	AVLNode<T, V>* rotateLeft(AVLNode<T, V>* x) {
		AVLNode<T, V>* y = x->right;
		AVLNode<T, V>* middle = y->left;
		y->left = x;
		x->right = middle;
		updateHeight(x);
		updateHeight(y);
		return y;
	}

	// Updates the height, then fixes the node if it is out of balance.
	AVLNode<T, V>* rebalance(AVLNode<T, V>* node) {
		updateHeight(node);
		int bf = balanceFactor(node);

		if (bf > 1) {                                   // left-heavy
			if (balanceFactor(node->left) < 0) {        // LR case
				node->left = rotateLeft(node->left);
			}
			return rotateRight(node);                   // LL case
		}
		if (bf < -1) {                                  // right-heavy
			if (balanceFactor(node->right) > 0) {       // RL case
				node->right = rotateRight(node->right);
			}
			return rotateLeft(node);                    // RR case
		}
		return node;
	}

	// 'created' becomes true only when a new node is made.
	AVLNode<T, V>* insert(AVLNode<T, V>* node, const T& timestamp, const V& value, bool& created) {
		if (node == nullptr) {
			created = true;
			return new AVLNode<T, V>(timestamp, value);
		}
		if (timestamp < node->timestamp) {
			node->left = insert(node->left, timestamp, value, created);
		}
		else if (node->timestamp < timestamp) {
			node->right = insert(node->right, timestamp, value, created);
		}
		else {
			node->items.push_back(value);   // same timestamp: add to its list
			return node;                    // shape unchanged, no rebalance needed
		}
		return rebalance(node);
	}

	// In-order walk that skips subtrees outside [t1, t2].
	template <typename Container>
	void rangeQuery(AVLNode<T, V>* node, const T& t1, const T& t2, Container& out) const {
		if (node == nullptr) {
			return;
		}
		if (t1 < node->timestamp) {                         // left side may hold matches
			rangeQuery(node->left, t1, t2, out);
		}
		if (!(node->timestamp < t1) && (t2 >= node->timestamp)) {   // t1 <= ts <= t2
			for (int i = 0; i < node->items.getSize(); i++) {
				out.push_back(node->items.get(i));
			}
		}
		if (node->timestamp < t2) {                         // right side may hold matches
			rangeQuery(node->right, t1, t2, out);
		}
	}

	template <typename Container>
	void fillInorder(AVLNode<T, V>* node, Container& out) const {
		if (node == nullptr) {
			return;
		}
		fillInorder(node->left, out);
		for (int i = 0; i < node->items.getSize(); i++) {
			out.push_back(node->items.get(i));
		}
		fillInorder(node->right, out);
	}

	void destroy(AVLNode<T, V>* node) {
		if (node == nullptr) {
			return;
		}
		destroy(node->left);
		destroy(node->right);
		delete node;
	}

public:
	AVL() : root(nullptr), count(0) {}
	~AVL() { 
		destroy(root); 
	}
	AVL(const AVL&) = delete;
	AVL& operator=(const AVL&) = delete;

	// Adds a reading under its timestamp. O(log n)

	void insert(const T& timestamp, const V& value) {
		bool created = false;
		root = insert(root, timestamp, value, created);
		if (created) {
			count++;
		}
	}
	
	DynamicArray<V>* search(const T& timestamp) {
		AVLNode<T, V>* cur = root;
		while (cur != nullptr) {
			if (timestamp < cur->timestamp) {
				cur = cur->left;
			}
			else if (cur->timestamp < timestamp) {
				cur = cur->right;
			}
			else {
				return &cur->items;
			}
		}
		return nullptr;
	}

	// Appends every reading with t1 <= timestamp <= t2 to 'out' (needs push_back). O(log n + k)
	template <typename Container>
	void rangeQuery(const T& t1, const T& t2, Container& out) const {
		rangeQuery(root, t1, t2, out);
	}

	// Appends all readings in time order to 'out'. O(n)
	template <typename Container>
	void inorder(Container& out) const {
		fillInorder(root, out);
	}

	int getSize() const { 
		return count; 
	}
	bool isEmpty() const { 
		return count == 0; 
	}
	int Height() const { 
		return height(root); 
	}
};