#include "AlertRecord.h"
#include <iostream>

using namespace std;

AlertRecord::AlertRecord() {
    head = NULL;
    tail = NULL;
    count = 0;
}

AlertRecord::~AlertRecord() {
    RecordNode* current = head;
    while (current != NULL) {
        RecordNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = NULL;
    tail = NULL;
    count = 0;
}

bool AlertRecord::addAlert(const Alert& alert) {
    if (findAlertById(alert.id) != NULL) {
        return false;
    }

    RecordNode* newNode = new RecordNode;
    newNode->data = alert;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    count++;
    return true;
}

void AlertRecord::displayAllAlerts() const {
    if (head == NULL) {
        cout << "No alert records found.\n";
        return;
    }

    printAlertTableHeader();
    RecordNode* current = head;
    while (current != NULL) {
        printAlertRow(current->data);
        current = current->next;
    }
    cout << "Total Alerts: " << count << "\n";
}

RecordNode* AlertRecord::findNodeById(int id) const {
    RecordNode* current = head;
    while (current != NULL) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Alert* AlertRecord::findAlertById(int id) {
    RecordNode* node = findNodeById(id);
    if (node == NULL) {
        return NULL;
    }
    return &(node->data);
}

const Alert* AlertRecord::findAlertById(int id) const {
    RecordNode* node = findNodeById(id);
    if (node == NULL) {
        return NULL;
    }
    return &(node->data);
}

bool AlertRecord::updateAlertStatus(int id, const string& newStatus) {
    Alert* target = findAlertById(id);
    if (target == NULL) {
        return false;
    }
    target->status = newStatus;
    return true;
}

bool AlertRecord::deleteAlert(int id) {
    if (head == NULL) {
        return false;
    }

    RecordNode* current = head;
    RecordNode* previous = NULL;

    while (current != NULL && current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    if (current == tail) {
        tail = previous;
    }

    delete current;
    count--;
    return true;
}

int AlertRecord::getCount() const {
    return count;
}

bool AlertRecord::isEmpty() const {
    return count == 0;
}
