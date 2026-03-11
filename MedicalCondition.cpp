#include "MedicalCondition.h"
#include <iostream>

// Default Constructor
MedicalCondition::MedicalCondition() : symptomDescription(""), severity(Severity::LOW) {
}

// Parameterized Constructor
MedicalCondition::MedicalCondition(const std::string& symptomDescription, Severity severity)
    : symptomDescription(symptomDescription), severity(severity) {
}

// Destructor
MedicalCondition::~MedicalCondition() {
}

// Getters
std::string MedicalCondition::getSymptomDescription() const {
    return symptomDescription;
}

Severity MedicalCondition::getSeverity() const {
    return severity;
}

std::string MedicalCondition::getSeverityString() const {
    switch (severity) {
        case Severity::LOW:
            return "Low";
        case Severity::MEDIUM:
            return "Medium";
        case Severity::HIGH:
            return "High";
        default:
            return "Unknown";
    }
}

// Setters
void MedicalCondition::setSymptomDescription(const std::string& symptomDescription) {
    this->symptomDescription = symptomDescription;
}

void MedicalCondition::setSeverity(Severity severity) {
    this->severity = severity;
}

// Display medical condition
void MedicalCondition::display() const {
    std::cout << "Symptom Description: " << symptomDescription << "\n";
    std::cout << "Severity Level: " << getSeverityString() << "\n";
}
