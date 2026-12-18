#ifndef ALERT_RECORD_H
#define ALERT_RECORD_H

#include "Alert.h"

struct RecordNode {
    Alert data;
    RecordNode* prev;
    RecordNode* next;
};

class AlertRecord {
private:
    RecordNode* head;
    RecordNode* tail;
    int count;

    RecordNode* findNodeById(int id) const;
    RecordNode* splitList(RecordNode* start);
    RecordNode* mergeSortedLists(RecordNode* first, RecordNode* second);
    RecordNode* mergeSort(RecordNode* start);
    void refreshTail();

public:
    AlertRecord();
    ~AlertRecord();

    bool addAlert(const Alert& alert);
    void displayAllAlerts() const;
    void displayAllAlertsReverse() const;
    void sortByTimestamp();
    Alert* findAlertById(int id);
    const Alert* findAlertById(int id) const;
    bool updateAlertStatus(int id, const std::string& newStatus);
    bool deleteAlert(int id);
    int getCount() const;
    bool isEmpty() const;
};

#endif
