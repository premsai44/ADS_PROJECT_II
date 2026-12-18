#ifndef ALERT_H
#define ALERT_H

#include <iostream>
#include <iomanip>
#include <string>

struct Alert {
    int id;
    int threatCode;
    int sourceCode;
    int severity;
    int timestampMinute;
    std::string status;
};

inline bool isValidThreatCode(int threatCode) {
    return threatCode >= 1 && threatCode <= 5;
}

inline bool isValidSeverity(int severity) {
    return severity >= 1 && severity <= 5;
}

inline std::string getThreatName(int threatCode) {
    switch (threatCode) {
        case 1: return "Malware";
        case 2: return "Phishing";
        case 3: return "Unauthorized Access";
        case 4: return "Suspicious Login";
        case 5: return "Data Breach";
        default: return "Unknown";
    }
}

inline std::string getSeverityName(int severity) {
    switch (severity) {
        case 1: return "Low";
        case 2: return "Medium";
        case 3: return "High";
        case 4: return "Very High";
        case 5: return "Critical";
        default: return "Unknown";
    }
}

inline void printAlertTableHeader() {
    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(22) << "Threat Type"
              << std::setw(10) << "Source"
              << std::setw(13) << "Severity"
              << std::setw(12) << "Time(min)"
              << std::setw(12) << "Status" << "\n";
    std::cout << "---------------------------------------------------------------------------\n";
}

inline void printAlertRow(const Alert& alert) {
    std::cout << std::left
              << std::setw(8) << alert.id
              << std::setw(22) << getThreatName(alert.threatCode)
              << std::setw(10) << alert.sourceCode
              << std::setw(13) << getSeverityName(alert.severity)
              << std::setw(12) << alert.timestampMinute
              << std::setw(12) << alert.status << "\n";
}

#endif
