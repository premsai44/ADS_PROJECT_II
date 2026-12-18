#include <iostream>
#include <string>
#include "Alert.h"
#include "AlertRecord.h"
#include "ThreatDetector.h"
#include "AlertQueue.h"
#include "ProcessingHistory.h"
#include "AlertPriority.h"
#include "AlertSearchTree.h"

using namespace std;

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter an integer value.\n";
    }
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    while (true) {
        int value = readInt(prompt);
        if (cin.eof()) {
            return minVal;
        }
        if (value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Input must be between " << minVal << " and " << maxVal << ".\n";
    }
}

bool addAlertToSystem(
    const Alert& alert,
    AlertRecord& records,
    ThreatDetector& detector,
    AlertQueue& incomingQueue,
    AlertSearchTree& searchTree
) {
    if (!records.addAlert(alert)) {
        return false;
    }
    detector.recordAlert(alert);
    incomingQueue.enqueue(alert);
    searchTree.insert(alert);
    return true;
}

void loadSampleAlerts(
    AlertRecord& records,
    ThreatDetector& detector,
    AlertQueue& incomingQueue,
    AlertSearchTree& searchTree
) {
    Alert samples[8];

    samples[0].id = 105;
    samples[0].threatCode = 1;
    samples[0].sourceCode = 201;
    samples[0].severity = 3;
    samples[0].timestampMinute = 5;
    samples[0].status = "Pending";

    samples[1].id = 102;
    samples[1].threatCode = 2;
    samples[1].sourceCode = 305;
    samples[1].severity = 2;
    samples[1].timestampMinute = 8;
    samples[1].status = "Pending";

    samples[2].id = 108;
    samples[2].threatCode = 3;
    samples[2].sourceCode = 201;
    samples[2].severity = 4;
    samples[2].timestampMinute = 10;
    samples[2].status = "Pending";

    samples[3].id = 101;
    samples[3].threatCode = 5;
    samples[3].sourceCode = 410;
    samples[3].severity = 5;
    samples[3].timestampMinute = 12;
    samples[3].status = "Pending";

    samples[4].id = 104;
    samples[4].threatCode = 4;
    samples[4].sourceCode = 201;
    samples[4].severity = 4;
    samples[4].timestampMinute = 13;
    samples[4].status = "Pending";

    samples[5].id = 103;
    samples[5].threatCode = 4;
    samples[5].sourceCode = 305;
    samples[5].severity = 1;
    samples[5].timestampMinute = 20;
    samples[5].status = "Pending";

    samples[6].id = 107;
    samples[6].threatCode = 1;
    samples[6].sourceCode = 512;
    samples[6].severity = 5;
    samples[6].timestampMinute = 25;
    samples[6].status = "Pending";

    samples[7].id = 106;
    samples[7].threatCode = 3;
    samples[7].sourceCode = 201;
    samples[7].severity = 2;
    samples[7].timestampMinute = 40;
    samples[7].status = "Pending";

    for (int i = 0; i < 8; i++) {
        addAlertToSystem(samples[i], records, detector, incomingQueue, searchTree);
    }
    cout << "8 sample alerts loaded into the system.\n";
}

void handleAddAlert(
    AlertRecord& records,
    ThreatDetector& detector,
    AlertQueue& incomingQueue,
    AlertSearchTree& searchTree
) {
    Alert alert;
    alert.id = readIntInRange("Enter Alert ID (positive integer): ", 1, 999999);
    if (records.findAlertById(alert.id) != NULL) {
        cout << "Alert ID " << alert.id << " already exists. Duplicate IDs are not allowed.\n";
        return;
    }

    cout << "\nThreat Types:\n"
         << "  1. Malware\n"
         << "  2. Phishing\n"
         << "  3. Unauthorized Access\n"
         << "  4. Suspicious Login\n"
         << "  5. Data Breach\n";
    alert.threatCode = readIntInRange("Select Threat Code (1-5): ", 1, 5);

    alert.sourceCode = readIntInRange("Enter Source Code (positive integer, e.g., 201): ", 1, 999999);

    cout << "\nSeverity Levels:\n"
         << "  1. Low\n"
         << "  2. Medium\n"
         << "  3. High\n"
         << "  4. Very High\n"
         << "  5. Critical\n";
    alert.severity = readIntInRange("Select Severity (1-5): ", 1, 5);

    alert.timestampMinute = readIntInRange("Enter Timestamp in Minutes (0 or greater): ", 0, 1000000);
    alert.status = "Pending";

    if (addAlertToSystem(alert, records, detector, incomingQueue, searchTree)) {
        cout << "\nAlert ID " << alert.id << " registered successfully.\n";
        if (detector.checkSourceBurst(alert.sourceCode, 10, 3)) {
            cout << "WARNING: Suspicious repeated activity detected from Source "
                 << alert.sourceCode << " (3+ alerts within 10 minutes).\n";
        }
    } else {
        cout << "Failed to add alert.\n";
    }
}

void handleSearchAlert(const AlertSearchTree& searchTree) {
    if (searchTree.isEmpty()) {
        cout << "No alerts exist in the system.\n";
        return;
    }

    int id = readIntInRange("Enter Alert ID to search: ", 1, 999999);
    Alert found;
    if (searchTree.search(id, found)) {
        cout << "\nAlert Found:\n";
        printAlertTableHeader();
        printAlertRow(found);
    } else {
        cout << "Alert ID " << id << " not found.\n";
    }
}

void handleDetectRepeatedThreats(const ThreatDetector& detector) {
    int windowMinutes = readIntInRange("Enter time window in minutes (e.g., 10): ", 1, 10000);
    int minOccurrences = readIntInRange("Enter minimum alert threshold in window (e.g., 2): ", 2, 1000);
    detector.detectRepeatedThreats(windowMinutes, minOccurrences);
}

void handleProcessNextIncoming(
    AlertRecord& records,
    AlertQueue& incomingQueue,
    AlertPriority& priorityHeap
) {
    Alert nextAlert;
    if (!incomingQueue.dequeue(nextAlert)) {
        cout << "Incoming alert queue is empty. Nothing to review.\n";
        return;
    }

    Alert* master = records.findAlertById(nextAlert.id);
    if (master == NULL || master->status == "Resolved") {
        cout << "Alert ID " << nextAlert.id << " is already resolved or removed.\n";
        return;
    }

    if (priorityHeap.insert(*master)) {
        cout << "Alert ID " << master->id << " moved from Incoming Queue to Priority Queue ("
             << getSeverityName(master->severity) << ").\n";
    } else {
        cout << "Alert ID " << master->id << " is already in the Priority Queue.\n";
    }
}

void handleProcessCriticalAlert(
    AlertRecord& records,
    AlertPriority& priorityHeap,
    ProcessingHistory& history,
    AlertSearchTree& searchTree
) {
    Alert highestAlert;
    if (!priorityHeap.extractMax(highestAlert)) {
        cout << "Priority queue is empty. Move incoming alerts to the priority queue first.\n";
        return;
    }

    Alert* master = records.findAlertById(highestAlert.id);
    if (master == NULL || master->status == "Resolved") {
        cout << "Alert ID " << highestAlert.id << " was already processed or removed.\n";
        return;
    }

    records.updateAlertStatus(highestAlert.id, "Resolved");
    searchTree.updateStatus(highestAlert.id, "Resolved");
    highestAlert.status = "Resolved";
    history.push(highestAlert);

    cout << "\nProcessed Highest Priority Alert:\n";
    printAlertTableHeader();
    printAlertRow(highestAlert);
    cout << "Status updated to Resolved and recorded in Processing History.\n";
}

void handleUpdateStatus(
    AlertRecord& records,
    AlertQueue& incomingQueue,
    AlertPriority& priorityHeap,
    ProcessingHistory& history,
    AlertSearchTree& searchTree
) {
    if (records.isEmpty()) {
        cout << "No alerts exist in the system.\n";
        return;
    }

    int id = readIntInRange("Enter Alert ID to update status: ", 1, 999999);
    Alert* master = records.findAlertById(id);
    if (master == NULL) {
        cout << "Alert ID " << id << " does not exist.\n";
        return;
    }

    cout << "Current Status: " << master->status << "\n";
    cout << "Select New Status:\n"
         << "  1. Pending\n"
         << "  2. Resolved\n";
    int choice = readIntInRange("Choice (1-2): ", 1, 2);
    string newStatus = (choice == 1) ? "Pending" : "Resolved";

    if (master->status == newStatus) {
        cout << "Alert ID " << id << " is already " << newStatus << ".\n";
        return;
    }

    records.updateAlertStatus(id, newStatus);
    searchTree.updateStatus(id, newStatus);

    if (newStatus == "Resolved") {
        incomingQueue.removeById(id);
        priorityHeap.removeById(id);
        history.push(*master);
    } else {
        history.removeById(id);
        incomingQueue.enqueue(*master);
    }

    cout << "Alert ID " << id << " status updated to " << newStatus << ".\n";
}

void handleDeleteAlert(
    AlertRecord& records,
    ThreatDetector& detector,
    AlertQueue& incomingQueue,
    AlertPriority& priorityHeap,
    ProcessingHistory& history,
    AlertSearchTree& searchTree
) {
    if (records.isEmpty()) {
        cout << "No alerts exist in the system.\n";
        return;
    }

    int id = readIntInRange("Enter Alert ID to delete: ", 1, 999999);
    Alert* master = records.findAlertById(id);
    if (master == NULL) {
        cout << "Alert ID " << id << " does not exist. Deletion cancelled.\n";
        return;
    }

    Alert copyAlert = *master;
    records.deleteAlert(id);
    detector.removeAlert(copyAlert);
    incomingQueue.removeById(id);
    priorityHeap.removeById(id);
    history.removeById(id);
    searchTree.remove(id);

    cout << "Alert ID " << id << " deleted from all system records and indexes.\n";
}

void printMenu() {
    cout << "\n========================================\n"
         << " Cyber Threat & Alert Management System \n"
         << "========================================\n"
         << "1.  Add New Security Alert\n"
         << "2.  Display All Alerts\n"
         << "3.  Search Alert by ID\n"
         << "4.  Detect Repeated Threats\n"
         << "5.  Display Pending Alert Queue\n"
         << "6.  Process Next Incoming Alert\n"
         << "7.  Display Highest Priority Alert\n"
         << "8.  Process Critical Alert\n"
         << "9.  Display Processing History\n"
         << "10. Display Alerts in Sorted Order\n"
         << "11. Display Threat Statistics\n"
         << "12. Update Alert Status\n"
         << "13. Delete Alert by ID\n"
         << "14. Exit\n"
         << "----------------------------------------\n";
}

int main() {
    AlertRecord records;
    ThreatDetector detector;
    AlertQueue incomingQueue;
    ProcessingHistory history;
    AlertPriority priorityHeap;
    AlertSearchTree searchTree;

    cout << "Welcome to the Cyber Threat and Alert Management System\n";
    int preload = readIntInRange("Load sample demonstration alerts? (1 = Yes, 0 = No): ", 0, 1);
    if (preload == 1) {
        loadSampleAlerts(records, detector, incomingQueue, searchTree);
    }

    while (true) {
        printMenu();
        int choice = readInt("Enter your choice: ");
        if (choice == -1 && cin.eof()) {
            break;
        }

        switch (choice) {
            case 1:
                handleAddAlert(records, detector, incomingQueue, searchTree);
                break;
            case 2:
                records.displayAllAlerts();
                break;
            case 3:
                handleSearchAlert(searchTree);
                break;
            case 4:
                handleDetectRepeatedThreats(detector);
                break;
            case 5:
                incomingQueue.displayQueue();
                break;
            case 6:
                handleProcessNextIncoming(records, incomingQueue, priorityHeap);
                break;
            case 7:
                priorityHeap.displayHighestPriority();
                break;
            case 8:
                handleProcessCriticalAlert(records, priorityHeap, history, searchTree);
                break;
            case 9:
                history.displayHistory();
                break;
            case 10:
                searchTree.displayInOrder();
                break;
            case 11:
                detector.displayThreatStatistics();
                break;
            case 12:
                handleUpdateStatus(records, incomingQueue, priorityHeap, history, searchTree);
                break;
            case 13:
                handleDeleteAlert(records, detector, incomingQueue, priorityHeap, history, searchTree);
                break;
            case 14:
                cout << "Exiting Cyber Threat and Alert Management System. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please select an option from 1 to 14.\n";
                break;
        }
    }

    return 0;
}
