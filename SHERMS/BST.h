#pragma once
#include <iostream>

class Node {
public:
    int severity;
    Node* left;
    Node* right;

    Node(int s) {
        severity = s;
        left = right = nullptr;
    }
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, int value) {
        if (node == nullptr) return new Node(value);
        if (value < node->severity) node->left = insert(node->left, value);
        else node->right = insert(node->right, value);
        return node;
    }

    void inorder(Node* node) const {
        if (node == nullptr) return;
        inorder(node->left);
        std::cout << node->severity << " ";
        inorder(node->right);
    }

    void destroy(Node* node) {
        if (node) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int value) { root = insert(root, value); }
    void display() const {
        inorder(root);
        std::cout << std::endl;
    }
};