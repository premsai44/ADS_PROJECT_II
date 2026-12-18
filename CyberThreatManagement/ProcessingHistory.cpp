#include "ProcessingHistory.h"
#include <iostream>

using namespace std;

ProcessingHistory::ProcessingHistory() {
    top = NULL;
    count = 0;
}

ProcessingHistory::~ProcessingHistory() {
    HistoryNode* current = top;
    while (current != NULL) {
        HistoryNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    top = NULL;
    count = 0;
}

bool ProcessingHistory::push(const Alert& alert) {
    if (containsId(alert.id)) {
        return false;
    }

    HistoryNode* newNode = new HistoryNode;
    newNode->data = alert;
    newNode->next = top;
    top = newNode;
    count++;
    return true;
}

bool ProcessingHistory::pop(Alert& outAlert) {
    if (top == NULL) {
        return false;
    }

    HistoryNode* temp = top;
    outAlert = temp->data;
    top = top->next;
    delete temp;
    count--;
    return true;
}

bool ProcessingHistory::peek(Alert& outAlert) const {
    if (top == NULL) {
        return false;
    }
    outAlert = top->data;
    return true;
}

bool ProcessingHistory::containsId(int id) const {
    HistoryNode* current = top;
    while (current != NULL) {
        if (current->data.id == id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool ProcessingHistory::removeById(int id) {
    if (isEmpty()) {
        return false;
    }

    ProcessingHistory tempStack;
    bool removed = false;
    Alert currentAlert;

    while (pop(currentAlert)) {
        if (currentAlert.id == id && !removed) {
            removed = true;
        } else {
            tempStack.push(currentAlert);
        }
    }

    while (tempStack.pop(currentAlert)) {
        push(currentAlert);
    }

    return removed;
}

bool ProcessingHistory::isEmpty() const {
    return count == 0;
}

int ProcessingHistory::getSize() const {
    return count;
}

void ProcessingHistory::displayHistory() const {
    if (top == NULL) {
        cout << "Processing history is empty.\n";
        return;
    }

    cout << "\n--- Processing History (Most Recently Processed First) ---\n";
    printAlertTableHeader();
    HistoryNode* current = top;
    while (current != NULL) {
        printAlertRow(current->data);
        current = current->next;
    }
    cout << "Total Processed Alerts: " << count << "\n";
}
