#include "ThreatDetector.h"
#include <iostream>

using namespace std;

ThreatDetector::ThreatDetector() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        buckets[i] = NULL;
    }
    for (int i = 0; i < 6; i++) {
        threatCounts[i] = 0;
        severityCounts[i] = 0;
    }
    totalAlerts = 0;
}

ThreatDetector::~ThreatDetector() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        SourceNode* current = buckets[i];
        while (current != NULL) {
            SourceNode* nextNode = current->next;
            delete[] current->timestamps;
            delete[] current->alertIds;
            delete current;
            current = nextNode;
        }
        buckets[i] = NULL;
    }
}

int ThreatDetector::hashFunction(int sourceCode) const {
    int key = sourceCode;
    if (key < 0) {
        key = -key;
    }
    return key % TABLE_SIZE;
}

SourceNode* ThreatDetector::findSourceNode(int sourceCode) const {
    int index = hashFunction(sourceCode);
    SourceNode* current = buckets[index];
    while (current != NULL) {
        if (current->sourceCode == sourceCode) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void ThreatDetector::ensureCapacity(SourceNode* node) {
    if (node->timeCount < node->capacity) {
        return;
    }
    int newCapacity = node->capacity * 2;
    int* newTimestamps = new int[newCapacity];
    int* newAlertIds = new int[newCapacity];
    for (int i = 0; i < node->timeCount; i++) {
        newTimestamps[i] = node->timestamps[i];
        newAlertIds[i] = node->alertIds[i];
    }
    delete[] node->timestamps;
    delete[] node->alertIds;
    node->timestamps = newTimestamps;
    node->alertIds = newAlertIds;
    node->capacity = newCapacity;
}

void ThreatDetector::insertTimestampSorted(SourceNode* node, int timestampMinute, int alertId) {
    ensureCapacity(node);
    int pos = node->timeCount - 1;
    while (pos >= 0 && node->timestamps[pos] > timestampMinute) {
        node->timestamps[pos + 1] = node->timestamps[pos];
        node->alertIds[pos + 1] = node->alertIds[pos];
        pos--;
    }
    node->timestamps[pos + 1] = timestampMinute;
    node->alertIds[pos + 1] = alertId;
    node->timeCount++;
}

int ThreatDetector::getMaxAlertsInWindow(const SourceNode* node, int windowMinutes, int& bestStart, int& bestEnd) const {
    if (node == NULL || node->timeCount == 0) {
        bestStart = 0;
        bestEnd = 0;
        return 0;
    }

    int left = 0;
    int maxCount = 0;
    bestStart = node->timestamps[0];
    bestEnd = node->timestamps[0];

    for (int right = 0; right < node->timeCount; right++) {
        while (node->timestamps[right] - node->timestamps[left] > windowMinutes) {
            left++;
        }
        int windowCount = right - left + 1;
        if (windowCount > maxCount) {
            maxCount = windowCount;
            bestStart = node->timestamps[left];
            bestEnd = node->timestamps[right];
        }
    }
    return maxCount;
}

void ThreatDetector::recordAlert(const Alert& alert) {
    int index = hashFunction(alert.sourceCode);
    SourceNode* node = findSourceNode(alert.sourceCode);

    if (node == NULL) {
        node = new SourceNode;
        node->sourceCode = alert.sourceCode;
        node->totalCount = 0;
        node->capacity = 8;
        node->timestamps = new int[node->capacity];
        node->alertIds = new int[node->capacity];
        node->timeCount = 0;
        node->next = buckets[index];
        buckets[index] = node;
    }

    node->totalCount++;
    insertTimestampSorted(node, alert.timestampMinute, alert.id);

    if (isValidThreatCode(alert.threatCode)) {
        threatCounts[alert.threatCode]++;
    }
    if (isValidSeverity(alert.severity)) {
        severityCounts[alert.severity]++;
    }
    totalAlerts++;
}

bool ThreatDetector::removeAlert(const Alert& alert) {
    int index = hashFunction(alert.sourceCode);
    SourceNode* current = buckets[index];
    SourceNode* previous = NULL;

    while (current != NULL && current->sourceCode != alert.sourceCode) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    int foundPos = -1;
    for (int i = 0; i < current->timeCount; i++) {
        if (current->alertIds[i] == alert.id) {
            foundPos = i;
            break;
        }
    }

    if (foundPos == -1) {
        return false;
    }

    for (int i = foundPos; i < current->timeCount - 1; i++) {
        current->timestamps[i] = current->timestamps[i + 1];
        current->alertIds[i] = current->alertIds[i + 1];
    }
    current->timeCount--;
    current->totalCount--;

    if (isValidThreatCode(alert.threatCode) && threatCounts[alert.threatCode] > 0) {
        threatCounts[alert.threatCode]--;
    }
    if (isValidSeverity(alert.severity) && severityCounts[alert.severity] > 0) {
        severityCounts[alert.severity]--;
    }
    if (totalAlerts > 0) {
        totalAlerts--;
    }

    if (current->totalCount == 0) {
        if (previous == NULL) {
            buckets[index] = current->next;
        } else {
            previous->next = current->next;
        }
        delete[] current->timestamps;
        delete[] current->alertIds;
        delete current;
    }

    return true;
}

bool ThreatDetector::checkSourceBurst(int sourceCode, int windowMinutes, int minOccurrences) const {
    SourceNode* node = findSourceNode(sourceCode);
    if (node == NULL) {
        return false;
    }
    int startMin = 0;
    int endMin = 0;
    int maxInWindow = getMaxAlertsInWindow(node, windowMinutes, startMin, endMin);
    return maxInWindow >= minOccurrences;
}

void ThreatDetector::detectRepeatedThreats(int windowMinutes, int minOccurrences) const {
    if (totalAlerts == 0) {
        cout << "No alerts recorded for threat analysis.\n";
        return;
    }

    bool foundRepeatedSource = false;
    bool foundSuspiciousBurst = false;

    cout << "\n--- Repeated Threat Sources (2 or more total alerts) ---\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        SourceNode* current = buckets[i];
        while (current != NULL) {
            if (current->totalCount >= 2) {
                cout << "Source " << current->sourceCode
                     << " -> Total Alerts: " << current->totalCount << "\n";
                foundRepeatedSource = true;
            }
            current = current->next;
        }
    }
    if (!foundRepeatedSource) {
        cout << "No repeated threat sources detected.\n";
    }

    cout << "\n--- Suspicious Burst Activity (" << minOccurrences
         << "+ alerts within " << windowMinutes << " minutes) ---\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        SourceNode* current = buckets[i];
        while (current != NULL) {
            int startMin = 0;
            int endMin = 0;
            int maxInWindow = getMaxAlertsInWindow(current, windowMinutes, startMin, endMin);
            if (maxInWindow >= minOccurrences) {
                cout << "ALERT: Source " << current->sourceCode
                     << " triggered " << maxInWindow << " alerts between minute "
                     << startMin << " and minute " << endMin << ".\n";
                foundSuspiciousBurst = true;
            }
            current = current->next;
        }
    }
    if (!foundSuspiciousBurst) {
        cout << "No suspicious burst activity detected in the given time window.\n";
    }
}

void ThreatDetector::displayThreatStatistics() const {
    if (totalAlerts == 0) {
        cout << "No alerts recorded. Threat statistics are unavailable.\n";
        return;
    }

    int uniqueSources = 0;
    int repeatedSources = 0;
    int topSourceCode = -1;
    int topSourceCount = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        SourceNode* current = buckets[i];
        while (current != NULL) {
            uniqueSources++;
            if (current->totalCount >= 2) {
                repeatedSources++;
            }
            if (current->totalCount > topSourceCount) {
                topSourceCount = current->totalCount;
                topSourceCode = current->sourceCode;
            }
            current = current->next;
        }
    }

    cout << "\n=== Threat Statistics ===\n";
    cout << "Total Alerts Recorded : " << totalAlerts << "\n";
    cout << "Unique Threat Sources : " << uniqueSources << "\n";
    cout << "Repeated Sources (2+) : " << repeatedSources << "\n";
    if (topSourceCode != -1) {
        cout << "Most Active Source    : " << topSourceCode
             << " (" << topSourceCount << " alerts)\n";
    }

    cout << "\nBy Threat Type:\n";
    for (int i = 1; i <= 5; i++) {
        cout << "  " << getThreatName(i) << ": " << threatCounts[i] << "\n";
    }

    cout << "\nBy Severity Level:\n";
    for (int i = 1; i <= 5; i++) {
        cout << "  " << getSeverityName(i) << ": " << severityCounts[i] << "\n";
    }
}
