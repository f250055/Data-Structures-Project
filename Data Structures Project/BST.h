#pragma once
#include <iostream>
using namespace std;

template <typename K, typename V>
class BST {
private:
	struct BSTNode {
		K key;
		V value;
		BSTNode* left;
		BSTNode* right;
		BSTNode(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) 
		{}
	};
	BSTNode* root;
	int size;

	BSTNode* insert(const K& key, const V& value, BSTNode* node, bool& inserted) {
		if (node == nullptr) {
			inserted = true;
			return new BSTNode(key, value);
		}
		if (key < node->key) {
			node->left = insert(key, value, node->left, inserted);
		}
		else if (node->key < key) {
			node->right = insert(key, value, node->right, inserted);
		}
		// equal key: inserted stays false
		return node;
	}
	BSTNode* deleteNode(const K& key, BSTNode* node, bool& removed) {
		if (node == nullptr) {
			return nullptr;
		}
		if (key < node->key) {
			node->left = deleteNode(key, node->left, removed);
		}
		else if (node->key < key) {
			node->right = deleteNode(key, node->right, removed);
		}
		else {
			removed = true;
			if (node->left == nullptr && node->right == nullptr) {
				delete node;
				return nullptr;
			}
			// One child 
			if (node->left == nullptr) {
				BSTNode* temp = node->right;
				delete node;
				return temp;
			} // one child
			if (node->right == nullptr) {
				BSTNode* temp = node->left;
				delete node;
				return temp;
			}
			// the inorder successor
			BSTNode* succ = inSuccess(node->right);
			K succKey = succ->key;
			node->key = succ->key;
			node->value = succ->value;
			bool unused = false;
			node->right = deleteNode(succKey, node->right, unused);
		}
		return node;
	}
	BSTNode* inSuccess(BSTNode* node) {
		while (node != nullptr && node->left != nullptr) {
			node = node->left;
		}
		return node;
	}
	int Height(BSTNode* node) const {
		if (node == nullptr) {
			return 0;
		}
		int x = Height(node->left);
		int y = Height(node->right);
		return x > y ? x + 1 : y + 1;
	}
	template <typename Container>
	void fillInorder(BSTNode* node, Container& out) const {
		if (!node) {
			return;
		}
		fillInorder(node->left, out);
		out.push_back(node->value);
		fillInorder(node->right, out);
	}
	void destroy(BSTNode* node) {
		if (!node) {
			return;
		}
		destroy(node->left);
		destroy(node->right);
		delete node;
	}
public:
	BST() : root(nullptr), size(0) {
	}
	~BST() {
		destroy(root);
	}
	BST(const BST&) = delete;
	BST& operator=(const BST&) = delete;

	// returns false if the key already exists

	bool insert(const K& key, const V& value) {
		bool inserted = false;
		root = insert(key, value, root, inserted);
		if (inserted) {
			size++;
		}
		return inserted;
	}
	// returns false if the key was not found

	bool deleteNode(const K& key) {
		bool removed = false;
		root = deleteNode(key, root, removed);
		if (removed) {
			size--;
		}
		return removed;
	}
	V* search(const K& key) {
		BSTNode* cur = root;
		while (cur != nullptr) {
			if (key < cur->key) {
				cur = cur->left;
			}
			else if (cur->key < key) {
				cur = cur->right;
			}
			else {
				return &cur->value;
			}
		}
		return nullptr;
	}
	// fills any container that has push_back (DynamicArray) with values in key order
	template <typename Container>
	void inorder(Container& out) const {
		fillInorder(root, out);
	}
	int getSize() const { 
		return size; 
	}
	bool isEmpty() const {
		return size == 0;
	}
	int Height() const {
		return Height(root);
	}
};