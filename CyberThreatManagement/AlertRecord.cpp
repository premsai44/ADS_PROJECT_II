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

RecordNode* AlertRecord::splitList(RecordNode* start) {
    RecordNode* fast = start;
    RecordNode* slow = start;
    while (fast->next != NULL && fast->next->next != NULL) {
        fast = fast->next->next;
        slow = slow->next;
    }
    RecordNode* secondHalf = slow->next;
    slow->next = NULL;
    if (secondHalf != NULL) {
        secondHalf->prev = NULL;
    }
    return secondHalf;
}

RecordNode* AlertRecord::mergeSortedLists(RecordNode* first, RecordNode* second) {
    if (first == NULL) {
        return second;
    }
    if (second == NULL) {
        return first;
    }

    bool takeFirst = false;
    if (first->data.timestampMinute != second->data.timestampMinute) {
        takeFirst = first->data.timestampMinute < second->data.timestampMinute;
    } else if (first->data.severity != second->data.severity) {
        takeFirst = first->data.severity > second->data.severity;
    } else {
        takeFirst = first->data.id < second->data.id;
    }

    if (takeFirst) {
        first->next = mergeSortedLists(first->next, second);
        if (first->next != NULL) {
            first->next->prev = first;
        }
        first->prev = NULL;
        return first;
    } else {
        second->next = mergeSortedLists(first, second->next);
        if (second->next != NULL) {
            second->next->prev = second;
        }
        second->prev = NULL;
        return second;
    }
}

RecordNode* AlertRecord::mergeSort(RecordNode* start) {
    if (start == NULL || start->next == NULL) {
        return start;
    }
    RecordNode* secondHalf = splitList(start);
    start = mergeSort(start);
    secondHalf = mergeSort(secondHalf);
    return mergeSortedLists(start, secondHalf);
}

void AlertRecord::refreshTail() {
    if (head == NULL) {
        tail = NULL;
        return;
    }
    RecordNode* current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    tail = current;
}

bool AlertRecord::addAlert(const Alert& alert) {
    if (findNodeById(alert.id) != NULL) {
        return false;
    }

    RecordNode* newNode = new RecordNode;
    newNode->data = alert;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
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

void AlertRecord::displayAllAlertsReverse() const {
    if (tail == NULL) {
        cout << "No alert records found.\n";
        return;
    }

    printAlertTableHeader();
    RecordNode* current = tail;
    while (current != NULL) {
        printAlertRow(current->data);
        current = current->prev;
    }
    cout << "Total Alerts: " << count << "\n";
}

void AlertRecord::sortByTimestamp() {
    if (head == NULL || head->next == NULL) {
        return;
    }
    head = mergeSort(head);
    refreshTail();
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
    RecordNode* current = findNodeById(id);
    if (current == NULL) {
        return false;
    }

    if (current->prev != NULL) {
        current->prev->next = current->next;
    } else {
        head = current->next;
    }

    if (current->next != NULL) {
        current->next->prev = current->prev;
    } else {
        tail = current->prev;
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
