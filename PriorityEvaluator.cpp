#include "PriorityEvaluator.h"
#include "Patient.h"
#include <algorithm>
#include <cctype>

// Helper function to convert string to lowercase
std::string toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Constructor
PriorityEvaluator::PriorityEvaluator() {
    // Initialize emergency keywords
    emergencyKeywords = {
        "chest pain", "heart attack", "breathing difficulty", "severe bleeding",
        "stroke", "unconscious", "severe burns", "poisoning", "shock",
        "severe trauma", "cardiac arrest", "not breathing", "seizure",
        "emergency", "critical", "life threatening"
    };

    // Initialize urgent keywords
    urgentKeywords = {
        "high fever", "severe pain", "fracture", "headache", "dizziness",
        "vomiting", "diarrhea", "dehydration", "infection", "asthma",
        "allergic reaction", "minor bleeding", "sprain", "cut", "urgent"
    };
}

// Destructor
PriorityEvaluator::~PriorityEvaluator() {
}

// Check if symptoms contain emergency keywords
bool PriorityEvaluator::hasEmergencySymptoms(const std::string& symptoms) const {
    std::string lowerSymptoms = toLowerCase(symptoms);
    for (const auto& keyword : emergencyKeywords) {
        if (lowerSymptoms.find(keyword) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// Check if symptoms contain urgent keywords
bool PriorityEvaluator::hasUrgentSymptoms(const std::string& symptoms) const {
    std::string lowerSymptoms = toLowerCase(symptoms);
    for (const auto& keyword : urgentKeywords) {
        if (lowerSymptoms.find(keyword) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// Check if age suggests higher priority
bool PriorityEvaluator::isHighRiskAge(int age) const {
    return age > 65 || age < 5;
}

// Evaluate priority based on patient age and symptoms
PriorityLevel PriorityEvaluator::evaluatePriority(const Patient& patient) const {
    // Check for emergency symptoms first (highest priority)
    if (hasEmergencySymptoms(patient.getMedicalCondition().getSymptomDescription())) {
        return PriorityLevel::EMERGENCY;
    }

    // Check for high-risk age with any symptoms
    if (isHighRiskAge(patient.getAge())) {
        // If also has urgent symptoms, still emergency for elderly/children
        if (hasUrgentSymptoms(patient.getMedicalCondition().getSymptomDescription())) {
            return PriorityLevel::EMERGENCY;
        }
        return PriorityLevel::URGENT;
    }

    // Check for urgent symptoms
    if (hasUrgentSymptoms(patient.getMedicalCondition().getSymptomDescription())) {
        return PriorityLevel::URGENT;
    }

    // Default priority
    return PriorityLevel::NORMAL;
}

// Get suggested priority as string
std::string PriorityEvaluator::getPriorityString(PriorityLevel priority) const {
    switch (priority) {
        case PriorityLevel::EMERGENCY:
            return "EMERGENCY";
        case PriorityLevel::URGENT:
            return "URGENT";
        case PriorityLevel::NORMAL:
        default:
            return "NORMAL";
    }
}

// Get evaluation reason
std::string PriorityEvaluator::getEvaluationReason(const Patient& patient) const {
    std::string symptoms = patient.getMedicalCondition().getSymptomDescription();
    std::string reason = "";

    if (hasEmergencySymptoms(symptoms)) {
        reason = "Emergency symptoms detected";
    }
    else if (isHighRiskAge(patient.getAge())) {
        reason = "High-risk age group (";
        reason += (patient.getAge() > 65) ? "senior citizen" : "child";
        reason += ")";
        if (hasUrgentSymptoms(symptoms)) {
            reason += " with urgent symptoms";
        }
    }
    else if (hasUrgentSymptoms(symptoms)) {
        reason = "Urgent symptoms detected";
    }
    else {
        reason = "Routine checkup";
    }

    return reason;
}
