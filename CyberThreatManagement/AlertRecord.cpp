#include "AlertRecord.h"
#include <iostream>

using namespace std;

AlertRecord::AlertRecord() {
    head = NULL;
    tail = NULL;
    freePool = NULL;
    undoTop = NULL;
    count = 0;
    poolSize = 0;
}

AlertRecord::~AlertRecord() {
    RecordNode* current = head;
    while (current != NULL) {
        RecordNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    while (freePool != NULL) {
        RecordNode* nextPool = freePool->next;
        delete freePool;
        freePool = nextPool;
    }
    while (undoTop != NULL) {
        UndoAction* nextUndo = undoTop->next;
        delete undoTop;
        undoTop = nextUndo;
    }
    head = NULL;
    tail = NULL;
    count = 0;
    poolSize = 0;
}

RecordNode* AlertRecord::allocateNode(const Alert& alert) {
    RecordNode* node = NULL;
    if (freePool != NULL) {
        node = freePool;
        freePool = freePool->next;
        poolSize--;
    } else {
        node = new RecordNode;
    }
    node->data = alert;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void AlertRecord::recycleNode(RecordNode* node) {
    node->prev = NULL;
    node->next = freePool;
    freePool = node;
    poolSize++;
}

void AlertRecord::pushUndo(int type, const Alert& snapshot, const string& previousStatus) {
    UndoAction* action = new UndoAction;
    action->type = type;
    action->snapshot = snapshot;
    action->previousStatus = previousStatus;
    action->next = undoTop;
    undoTop = action;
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

bool AlertRecord::compareAlerts(const Alert& a, const Alert& b) const {
    if (a.timestampMinute != b.timestampMinute) {
        return a.timestampMinute < b.timestampMinute;
    }
    if (a.severity != b.severity) {
        return a.severity > b.severity;
    }
    return a.id < b.id;
}

RecordNode* AlertRecord::splitBySize(RecordNode* start, int size) {
    RecordNode* current = start;
    for (int i = 1; current != NULL && i < size; i++) {
        current = current->next;
    }
    if (current == NULL) {
        return NULL;
    }
    RecordNode* rest = current->next;
    current->next = NULL;
    if (rest != NULL) {
        rest->prev = NULL;
    }
    return rest;
}

RecordNode* AlertRecord::mergePair(RecordNode* first, RecordNode* second, RecordNode*& mergedTail) {
    RecordNode dummy;
    dummy.prev = NULL;
    dummy.next = NULL;
    RecordNode* current = &dummy;

    while (first != NULL && second != NULL) {
        if (compareAlerts(first->data, second->data)) {
            current->next = first;
            first->prev = current;
            first = first->next;
        } else {
            current->next = second;
            second->prev = current;
            second = second->next;
        }
        current = current->next;
    }

    RecordNode* remaining = (first != NULL) ? first : second;
    while (remaining != NULL) {
        current->next = remaining;
        remaining->prev = current;
        current = current->next;
        remaining = remaining->next;
    }

    mergedTail = current;
    RecordNode* mergedHead = dummy.next;
    if (mergedHead != NULL) {
        mergedHead->prev = NULL;
    }
    return mergedHead;
}

bool AlertRecord::addAlert(const Alert& alert) {
    if (findNodeById(alert.id) != NULL) {
        return false;
    }

    RecordNode* newNode = allocateNode(alert);
    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count++;
    pushUndo(1, alert, "");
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

    RecordNode dummy;
    dummy.prev = NULL;
    dummy.next = head;

    for (int step = 1; step < count; step *= 2) {
        RecordNode* prevTail = &dummy;
        RecordNode* current = dummy.next;

        while (current != NULL) {
            RecordNode* left = current;
            RecordNode* right = splitBySize(left, step);
            current = splitBySize(right, step);

            RecordNode* mergedTail = NULL;
            RecordNode* mergedHead = mergePair(left, right, mergedTail);
            prevTail->next = mergedHead;
            if (mergedHead != NULL) {
                mergedHead->prev = prevTail;
            }
            if (mergedTail != NULL) {
                prevTail = mergedTail;
            }
        }
    }

    head = dummy.next;
    if (head != NULL) {
        head->prev = NULL;
    }
    tail = head;
    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }
}

bool AlertRecord::undoLastAction() {
    if (undoTop == NULL) {
        return false;
    }

    UndoAction* action = undoTop;
    undoTop = undoTop->next;

    if (action->type == 1) {
        RecordNode* node = findNodeById(action->snapshot.id);
        if (node != NULL) {
            if (node->prev != NULL) {
                node->prev->next = node->next;
            } else {
                head = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            } else {
                tail = node->prev;
            }
            recycleNode(node);
            count--;
        }
    } else if (action->type == 2) {
        RecordNode* node = findNodeById(action->snapshot.id);
        if (node != NULL) {
            node->data.status = action->previousStatus;
        }
    } else if (action->type == 3) {
        if (findNodeById(action->snapshot.id) == NULL) {
            RecordNode* restored = allocateNode(action->snapshot);
            if (head == NULL) {
                head = restored;
                tail = restored;
            } else {
                tail->next = restored;
                restored->prev = tail;
                tail = restored;
            }
            count++;
        }
    }

    delete action;
    return true;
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
    pushUndo(2, *target, target->status);
    target->status = newStatus;
    return true;
}

bool AlertRecord::deleteAlert(int id) {
    RecordNode* current = findNodeById(id);
    if (current == NULL) {
        return false;
    }

    pushUndo(3, current->data, current->data.status);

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

    recycleNode(current);
    count--;
    return true;
}

int AlertRecord::getCount() const {
    return count;
}

int AlertRecord::getPoolSize() const {
    return poolSize;
}

bool AlertRecord::isEmpty() const {
    return count == 0;
}
