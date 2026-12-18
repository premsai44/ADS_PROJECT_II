#ifndef THREAT_DETECTOR_H
#define THREAT_DETECTOR_H

#include "Alert.h"

struct SourceNode {
    int sourceCode;
    int totalCount;
    int* timestamps;
    int* alertIds;
    int timeCount;
    int capacity;
    SourceNode* next;
};

class ThreatDetector {
private:
    static const int TABLE_SIZE = 31;
    SourceNode* buckets[TABLE_SIZE];
    int threatCounts[6];
    int severityCounts[6];
    int totalAlerts;

    int hashFunction(int sourceCode) const;
    SourceNode* findSourceNode(int sourceCode) const;
    void ensureCapacity(SourceNode* node);
    void insertTimestampSorted(SourceNode* node, int timestampMinute, int alertId);
    int getMaxAlertsInWindow(const SourceNode* node, int windowMinutes, int& bestStart, int& bestEnd) const;

public:
    ThreatDetector();
    ~ThreatDetector();

    void recordAlert(const Alert& alert);
    bool removeAlert(const Alert& alert);
    bool checkSourceBurst(int sourceCode, int windowMinutes, int minOccurrences) const;
    void detectRepeatedThreats(int windowMinutes, int minOccurrences) const;
    void displayThreatStatistics() const;
};

#endif
