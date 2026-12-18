#include "AlertPriority.h"
#include <iostream>

using namespace std;

AlertPriority::AlertPriority() {
    capacity = 16;
    size = 0;
    heap = new Alert[capacity];
}

AlertPriority::~AlertPriority() {
    delete[] heap;
    heap = NULL;
    size = 0;
    capacity = 0;
}

void AlertPriority::ensureCapacity() {
    if (size < capacity) {
        return;
    }
    int newCapacity = capacity * 2;
    Alert* newHeap = new Alert[newCapacity];
    for (int i = 0; i < size; i++) {
        newHeap[i] = heap[i];
    }
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

void AlertPriority::swapAlerts(Alert& a, Alert& b) {
    Alert temp = a;
    a = b;
    b = temp;
}

bool AlertPriority::hasHigherPriority(const Alert& a, const Alert& b) const {
    if (a.severity != b.severity) {
        return a.severity > b.severity;
    }
    if (a.timestampMinute != b.timestampMinute) {
        return a.timestampMinute < b.timestampMinute;
    }
    return a.id < b.id;
}

void AlertPriority::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (hasHigherPriority(heap[index], heap[parent])) {
            swapAlerts(heap[index], heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void AlertPriority::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < size && hasHigherPriority(heap[left], heap[highest])) {
            highest = left;
        }
        if (right < size && hasHigherPriority(heap[right], heap[highest])) {
            highest = right;
        }

        if (highest != index) {
            swapAlerts(heap[index], heap[highest]);
            index = highest;
        } else {
            break;
        }
    }
}

bool AlertPriority::insert(const Alert& alert) {
    if (containsId(alert.id)) {
        return false;
    }
    ensureCapacity();
    heap[size] = alert;
    heapifyUp(size);
    size++;
    return true;
}

bool AlertPriority::extractMax(Alert& outAlert) {
    if (size == 0) {
        return false;
    }
    outAlert = heap[0];
    heap[0] = heap[size - 1];
    size--;
    if (size > 0) {
        heapifyDown(0);
    }
    return true;
}

bool AlertPriority::peekMax(Alert& outAlert) const {
    if (size == 0) {
        return false;
    }
    outAlert = heap[0];
    return true;
}

bool AlertPriority::containsId(int id) const {
    for (int i = 0; i < size; i++) {
        if (heap[i].id == id) {
            return true;
        }
    }
    return false;
}

bool AlertPriority::removeById(int id) {
    int targetIndex = -1;
    for (int i = 0; i < size; i++) {
        if (heap[i].id == id) {
            targetIndex = i;
            break;
        }
    }
    if (targetIndex == -1) {
        return false;
    }

    heap[targetIndex] = heap[size - 1];
    size--;
    if (targetIndex < size) {
        heapifyUp(targetIndex);
        heapifyDown(targetIndex);
    }
    return true;
}

bool AlertPriority::isEmpty() const {
    return size == 0;
}

int AlertPriority::getSize() const {
    return size;
}

void AlertPriority::displayHighestPriority() const {
    if (size == 0) {
        cout << "Priority queue is empty. Review incoming alerts first.\n";
        return;
    }

    cout << "\n--- Highest Priority Alert (Max Heap Top) ---\n";
    printAlertTableHeader();
    printAlertRow(heap[0]);
    cout << "Total Alerts in Priority Queue: " << size << "\n";
}
