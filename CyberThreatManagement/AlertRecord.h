#ifndef ALERT_RECORD_H
#define ALERT_RECORD_H

#include "Alert.h"

struct RecordNode {
    Alert data;
    RecordNode* prev;
    RecordNode* next;
};

struct UndoAction {
    int type;
    Alert snapshot;
    std::string previousStatus;
    UndoAction* next;
};

class AlertRecord {
private:
    RecordNode* head;
    RecordNode* tail;
    RecordNode* freePool;
    UndoAction* undoTop;
    int count;
    int poolSize;

    RecordNode* allocateNode(const Alert& alert);
    void recycleNode(RecordNode* node);
    void pushUndo(int type, const Alert& snapshot, const std::string& previousStatus);
    RecordNode* findNodeById(int id) const;
    RecordNode* splitBySize(RecordNode* start, int size);
    RecordNode* mergePair(RecordNode* first, RecordNode* second, RecordNode*& mergedTail);
    bool compareAlerts(const Alert& a, const Alert& b) const;

public:
    AlertRecord();
    ~AlertRecord();

    bool addAlert(const Alert& alert);
    void displayAllAlerts() const;
    void displayAllAlertsReverse() const;
    void sortByTimestamp();
    bool undoLastAction();
    Alert* findAlertById(int id);
    const Alert* findAlertById(int id) const;
    bool updateAlertStatus(int id, const std::string& newStatus);
    bool deleteAlert(int id);
    int getCount() const;
    int getPoolSize() const;
    bool isEmpty() const;
};

#endif
