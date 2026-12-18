#ifndef PROCESSING_HISTORY_H
#define PROCESSING_HISTORY_H

#include "Alert.h"

struct HistoryNode {
    Alert data;
    HistoryNode* next;
};

class ProcessingHistory {
private:
    HistoryNode* top;
    int count;

public:
    ProcessingHistory();
    ~ProcessingHistory();

    bool push(const Alert& alert);
    bool pop(Alert& outAlert);
    bool peek(Alert& outAlert) const;
    bool containsId(int id) const;
    bool removeById(int id);
    bool isEmpty() const;
    int getSize() const;
    void displayHistory() const;
};

#endif
