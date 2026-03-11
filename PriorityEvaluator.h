#ifndef PRIORITYEVALUATOR_H
#define PRIORITYEVALUATOR_H

#include <string>
#include <vector>
#include "PriorityLevel.h"

// Forward declaration
class Patient;

class PriorityEvaluator {
private:
    // List of emergency keywords (case-insensitive)
    std::vector<std::string> emergencyKeywords;
    // List of urgent keywords (case-insensitive)
    std::vector<std::string> urgentKeywords;

public:
    // Constructor
    PriorityEvaluator();
    
    // Destructor
    ~PriorityEvaluator();

    // Evaluate priority based on patient age and symptoms
    PriorityLevel evaluatePriority(const Patient& patient) const;

    // Get suggested priority as string
    std::string getPriorityString(PriorityLevel priority) const;

    // Check if symptoms contain emergency keywords
    bool hasEmergencySymptoms(const std::string& symptoms) const;

    // Check if symptoms contain urgent keywords
    bool hasUrgentSymptoms(const std::string& symptoms) const;

    // Check if age suggests higher priority
    bool isHighRiskAge(int age) const;

    // Get evaluation reason
    std::string getEvaluationReason(const Patient& patient) const;
};

#endif // PRIORITYEVALUATOR_H
