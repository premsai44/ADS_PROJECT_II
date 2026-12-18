#ifndef ALERT_QUEUE_H
#define ALERT_QUEUE_H

#include "Alert.h"

struct QueueNode {
    Alert data;
    QueueNode* next;
};

class AlertQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    AlertQueue();
    ~AlertQueue();

    bool enqueue(const Alert& alert);
    bool dequeue(Alert& outAlert);
    bool peek(Alert& outAlert) const;
    bool containsId(int id) const;
    bool removeById(int id);
    bool isEmpty() const;
    int getSize() const;
    void displayQueue() const;
};

#endif
