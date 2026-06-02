#pragma once
#include <vector>
#include <iostream>
#include "Patient.h"

class PriorityQueue {
private:
	std::vector<Patient> queue;

	int parent(int i) { return (i - 1) / 2; }
	int left(int i) { return 2 * i + 1; }
	int right(int i) { return 2 * i + 2; }

	void heapifyUp(int i) {
		while (i > 0 && queue[parent(i)].severity > queue[i].severity) {
			std::swap(queue[i], queue[parent(i)]);
			i = parent(i);
		}
	}

	void heapifyDown(int i) {
		int smallest = i;
		if (left(i) < queue.size() && queue[left(i)].severity < queue[smallest].severity) smallest = left(i);
		if (right(i) < queue.size() && queue[right(i)].severity < queue[smallest].severity) smallest = right(i);
		if (smallest != i) {
			std::swap(queue[i], queue[smallest]);
			heapifyDown(smallest);
		}
	}

public:
	void enqueue(const Patient& p) {
		queue.push_back(p);
		heapifyUp(queue.size() - 1);
	}

	Patient dequeue() {
		Patient min = queue[0];
		queue[0] = queue.back();
		queue.pop_back();
		if (!queue.empty()) heapifyDown(0);
		return min;
	}

	bool empty() const { return queue.empty(); }
	size_t size() const { return queue.size(); }

	void display() const {
		std::cout << "Queue size: " << queue.size() << "\n";
		for (const auto& p : queue) {
			std::cout << "ID: " << p.id << " | Severity: " << p.severity << "\n";
		}
	}
};
