#pragma once
#include "DynamicArray.h"
#include <stdexcept>
using namespace std;

struct Edge {
	int to;
	double capacityKW;
	Edge(int to = 0, double capacityKW = 0.0) : to(to), capacityKW(capacityKW) {}
};

class Graph {
private:
	DynamicArray<DynamicArray<Edge>> adj;   // adj[u] = links leaving u
	int numNodes;

	void checkNode(int u) const {
		if (u < 0 || u >= numNodes) {
			throw out_of_range("Graph: room does not exist");
		}
	}

public:
	Graph() : numNodes(0) {}

	// Adds a room with no links. O(1) amortized
	void addNode() {
		adj.push_back(DynamicArray<Edge>());
		numNodes++;
	}

	int getNodeCount() const {
		return numNodes;
	}

	// Links u and v in BOTH directions. If the link already exists its capacity is updated.
	// Throws if a room is missing, u == v, or cap <= 0. O(deg u + deg v)
	void addEdge(int u, int v, double cap) {
		checkNode(u);
		checkNode(v);
		if (u == v) {
			throw invalid_argument("Graph: a room cannot be linked to itself");
		}
		if (cap <= 0) {
			throw invalid_argument("Graph: link capacity must be positive");
		}
		setOneWay(u, v, cap);
		setOneWay(v, u, cap);
	}

	// All links leaving u. O(1)
	const DynamicArray<Edge>& neighbors(int u) const {
		checkNode(u);
		return adj[u];
	}

	// Capacity of the link u-v, or 0 if there is none. O(deg u)
	double edgeCapacity(int u, int v) const {
		checkNode(u);
		checkNode(v);
		for (int i = 0; i < adj[u].getSize(); i++) {
			if (adj[u][i].to == v) {
				return adj[u][i].capacityKW;
			}
		}
		return 0.0;
	}

	// Breadth-first order from src: nearest rooms first. Only links with capacity
	// >= minCapacity are used (default 0 = every link). Rooms that cannot be reached
	// do not appear. The queue is a DynamicArray plus a head index. O(V + E)
	DynamicArray<int> bfsOrder(int src, double minCapacity = 0.0) const {
		checkNode(src);
		DynamicArray<bool> visited;
		for (int i = 0; i < numNodes; i++) {
			visited.push_back(false);
		}
		DynamicArray<int> queue;      // doubles as the result: it holds rooms in visit order
		int head = 0;                 // front of the queue
		queue.push_back(src);
		visited[src] = true;          // mark when ENQUEUED so no room is queued twice
		while (head < queue.getSize()) {
			int u = queue[head++];
			const DynamicArray<Edge>& links = adj[u];
			for (int i = 0; i < links.getSize(); i++) {
				int v = links[i].to;
				if (!visited[v] && links[i].capacityKW + 1e-9 >= minCapacity) {
					visited[v] = true;
					queue.push_back(v);
				}
			}
		}
		return queue;
	}

private:
	// Adds or updates the edge u -> v.
	void setOneWay(int u, int v, double cap) {
		for (int i = 0; i < adj[u].getSize(); i++) {
			if (adj[u][i].to == v) {
				adj[u][i].capacityKW = cap;
				return;
			}
		}
		adj[u].push_back(Edge(v, cap));
	}
};
