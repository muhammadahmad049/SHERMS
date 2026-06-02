#pragma once
#include <iostream>

class HistoryNode {
public:
    int patientId;
    HistoryNode* next;
    HistoryNode* prev;

    HistoryNode(int id) {
        patientId = id;
        next = nullptr;
        prev = nullptr;
    }
};

class DoublyLinkedList {
private:
    HistoryNode* head;

public:
    DoublyLinkedList() : head(nullptr) {}
    ~DoublyLinkedList() {
        HistoryNode* current = head;
        while (current != nullptr) {
            HistoryNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void insert(int id) {
        HistoryNode* newNode = new HistoryNode(id);
        if (head == nullptr) {
            head = newNode;
            return;
        }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
};