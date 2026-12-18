#include "AlertQueue.h"
#include <iostream>

using namespace std;

AlertQueue::AlertQueue() {
    front = NULL;
    rear = NULL;
    count = 0;
}

AlertQueue::~AlertQueue() {
    QueueNode* current = front;
    while (current != NULL) {
        QueueNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    front = NULL;
    rear = NULL;
    count = 0;
}

bool AlertQueue::enqueue(const Alert& alert) {
    if (containsId(alert.id)) {
        return false;
    }

    QueueNode* newNode = new QueueNode;
    newNode->data = alert;
    newNode->next = NULL;

    if (rear == NULL) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    count++;
    return true;
}

bool AlertQueue::dequeue(Alert& outAlert) {
    if (front == NULL) {
        return false;
    }

    QueueNode* temp = front;
    outAlert = temp->data;
    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    delete temp;
    count--;
    return true;
}

bool AlertQueue::peek(Alert& outAlert) const {
    if (front == NULL) {
        return false;
    }
    outAlert = front->data;
    return true;
}

bool AlertQueue::containsId(int id) const {
    QueueNode* current = front;
    while (current != NULL) {
        if (current->data.id == id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool AlertQueue::removeById(int id) {
    if (front == NULL) {
        return false;
    }

    QueueNode* current = front;
    QueueNode* previous = NULL;

    while (current != NULL && current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (previous == NULL) {
        front = current->next;
    } else {
        previous->next = current->next;
    }

    if (current == rear) {
        rear = previous;
    }

    delete current;
    count--;
    return true;
}

bool AlertQueue::isEmpty() const {
    return count == 0;
}

int AlertQueue::getSize() const {
    return count;
}

void AlertQueue::displayQueue() const {
    if (front == NULL) {
        cout << "Incoming alert queue is empty.\n";
        return;
    }

    cout << "\n--- Pending Incoming Alert Queue (FIFO Order) ---\n";
    printAlertTableHeader();
    QueueNode* current = front;
    while (current != NULL) {
        printAlertRow(current->data);
        current = current->next;
    }
    cout << "Pending Queue Size: " << count << "\n";
}
