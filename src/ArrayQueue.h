#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

#include "Person.h"
#include <iostream>
#include <iomanip>

/**
 * Circular Array-based Queue (FIFO) for waiting people on the left bank.
 */
class ArrayQueue {
private:
    static const int MAX_CAPACITY = 50;
    Person data[MAX_CAPACITY];
    int frontIdx;
    int rearIdx;
    int count;

public:
    ArrayQueue() : frontIdx(0), rearIdx(-1), count(0) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == MAX_CAPACITY;
    }

    int size() const {
        return count;
    }

    void clear() {
        frontIdx = 0;
        rearIdx = -1;
        count = 0;
    }

    bool enqueue(const Person& p) {
        if (isFull()) {
            return false;
        }
        rearIdx = (rearIdx + 1) % MAX_CAPACITY;
        data[rearIdx] = p;
        count++;
        return true;
    }

    bool dequeue(Person& out) {
        if (isEmpty()) {
            return false;
        }
        out = data[frontIdx];
        frontIdx = (frontIdx + 1) % MAX_CAPACITY;
        count--;
        return true;
    }

    bool peek(Person& out) const {
        if (isEmpty()) {
            return false;
        }
        out = data[frontIdx];
        return true;
    }

    bool containsId(int id) const {
        for (int i = 0; i < count; ++i) {
            int idx = (frontIdx + i) % MAX_CAPACITY;
            if (data[idx].id == id) {
                return true;
            }
        }
        return false;
    }

    bool findById(int id, Person& out) const {
        for (int i = 0; i < count; ++i) {
            int idx = (frontIdx + i) % MAX_CAPACITY;
            if (data[idx].id == id) {
                out = data[idx];
                return true;
            }
        }
        return false;
    }

    bool updateById(int id, const std::string& newName, bool newIsHeavy) {
        for (int i = 0; i < count; ++i) {
            int idx = (frontIdx + i) % MAX_CAPACITY;
            if (data[idx].id == id) {
                data[idx].name = newName;
                data[idx].isHeavy = newIsHeavy;
                return true;
            }
        }
        return false;
    }

    /**
     * Deletes a person by ID while preserving FIFO order of remaining elements.
     */
    bool removeById(int id, Person& removed) {
        int foundPos = -1;
        for (int i = 0; i < count; ++i) {
            int idx = (frontIdx + i) % MAX_CAPACITY;
            if (data[idx].id == id) {
                foundPos = i;
                removed = data[idx];
                break;
            }
        }
        if (foundPos == -1) {
            return false;
        }

        // Shift subsequent elements one step toward front
        for (int i = foundPos; i < count - 1; ++i) {
            int curr = (frontIdx + i) % MAX_CAPACITY;
            int next = (frontIdx + i + 1) % MAX_CAPACITY;
            data[curr] = data[next];
        }
        rearIdx = (rearIdx - 1 + MAX_CAPACITY) % MAX_CAPACITY;
        count--;
        if (count == 0) {
            frontIdx = 0;
            rearIdx = -1;
        }
        return true;
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "  [EMPTY]\n";
            return;
        }
        std::cout << "  FRONT -> ";
        for (int i = 0; i < count; ++i) {
            int idx = (frontIdx + i) % MAX_CAPACITY;
            const Person& p = data[idx];
            std::cout << "[P" << p.id << ": " << p.name
                      << (p.isHeavy ? " *HEAVY*" : "") << "]";
            if (i < count - 1) {
                std::cout << " -> ";
            }
        }
        std::cout << " <- REAR\n";
    }
};

#endif // ARRAY_QUEUE_H
