#ifndef ALERT_PRIORITY_H
#define ALERT_PRIORITY_H

#include "Alert.h"

class AlertPriority {
private:
    Alert* heap;
    int size;
    int capacity;

    void ensureCapacity();
    void swapAlerts(Alert& a, Alert& b);
    bool hasHigherPriority(const Alert& a, const Alert& b) const;
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    AlertPriority();
    ~AlertPriority();

    bool insert(const Alert& alert);
    bool extractMax(Alert& outAlert);
    bool peekMax(Alert& outAlert) const;
    bool containsId(int id) const;
    bool removeById(int id);
    bool isEmpty() const;
    int getSize() const;
    void displayHighestPriority() const;
};

#endif
