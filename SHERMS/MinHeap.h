#pragma once
#include <vector>
#include <algorithm>
#include <iostream>
#include "Patient.h"

class MinHeap {
private:
    std::vector<Patient> heap;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index].severity < heap[parent].severity) {
                std::swap(heap[index], heap[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        int size = heap.size();
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size && heap[left].severity < heap[smallest].severity)
                smallest = left;
            if (right < size && heap[right].severity < heap[smallest].severity)
                smallest = right;

            if (smallest != index) {
                std::swap(heap[index], heap[smallest]);
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    void insert(Patient p) {
        heap.push_back(p);
        heapifyUp(heap.size() - 1);
    }

    Patient extractMin() {
        Patient root = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty())
            heapifyDown(0);
        return root;
    }

    bool empty() const { return heap.empty(); }
};