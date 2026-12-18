#ifndef ALERT_RECORD_H
#define ALERT_RECORD_H

#include "Alert.h"

struct RecordNode {
    Alert data;
    RecordNode* next;
};

class AlertRecord {
private:
    RecordNode* head;
    RecordNode* tail;
    int count;

    RecordNode* findNodeById(int id) const;

public:
    AlertRecord();
    ~AlertRecord();

    bool addAlert(const Alert& alert);
    void displayAllAlerts() const;
    Alert* findAlertById(int id);
    const Alert* findAlertById(int id) const;
    bool updateAlertStatus(int id, const std::string& newStatus);
    bool deleteAlert(int id);
    int getCount() const;
    bool isEmpty() const;
};

#endif
