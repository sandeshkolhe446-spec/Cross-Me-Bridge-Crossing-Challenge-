#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include "Person.h"
#include <iostream>

/**
 * Singly Linked List-based Stack (LIFO) for temporary storage (heavy person waits here).
 */
class LinkedStack {
private:
    struct Node {
        Person data;
        Node* next;
        Node(const Person& p, Node* n = nullptr) : data(p), next(n) {}
    };

    Node* topNode;
    int count;

public:
    LinkedStack() : topNode(nullptr), count(0) {}

    ~LinkedStack() {
        clear();
    }

    // Prevent accidental shallow copies
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    bool isEmpty() const {
        return topNode == nullptr;
    }

    int size() const {
        return count;
    }

    void clear() {
        while (topNode != nullptr) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
        count = 0;
    }

    void push(const Person& p) {
        topNode = new Node(p, topNode);
        count++;
    }

    bool pop(Person& out) {
        if (isEmpty()) {
            return false;
        }
        Node* temp = topNode;
        out = temp->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    bool peek(Person& out) const {
        if (isEmpty()) {
            return false;
        }
        out = topNode->data;
        return true;
    }

    bool containsId(int id) const {
        Node* curr = topNode;
        while (curr != nullptr) {
            if (curr->data.id == id) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "  [EMPTY - heavy waits here]\n";
            return;
        }
        std::cout << "  TOP -> ";
        Node* curr = topNode;
        while (curr != nullptr) {
            std::cout << "[P" << curr->data.id << ": " << curr->data.name
                      << (curr->data.isHeavy ? " *HEAVY*" : "") << "]";
            if (curr->next != nullptr) {
                std::cout << " -> ";
            }
            curr = curr->next;
        }
        std::cout << " -> BOTTOM\n";
    }
};

#endif // LINKED_STACK_H
