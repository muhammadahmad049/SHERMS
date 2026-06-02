#pragma once
#include <iostream>

class CircularQueue {
private:
    int arr[100];
    int front;
    int rear;

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() const { return front == -1; }
    bool isFull() const { return (rear + 1) % 100 == front; }

    void enqueue(int value) {
        if (isFull()) {
            std::cout << "Queue Full\n";
            return;
        }
        if (front == -1) front = 0;
        rear = (rear + 1) % 100;
        arr[rear] = value;
    }

    int dequeue() {
        if (isEmpty()) {
            std::cout << "Queue Empty\n";
            return -1;
        }
        int value = arr[front];
        if (front == rear) front = rear = -1;
        else front = (front + 1) % 100;
        return value;
    }
};