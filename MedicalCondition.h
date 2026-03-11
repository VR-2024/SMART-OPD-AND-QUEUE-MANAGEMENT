#ifndef MEDICALCONDITION_H
#define MEDICALCONDITION_H

#include <string>

enum class Severity {
    LOW,
    MEDIUM,
    HIGH
};

class MedicalCondition {
private:
    std::string symptomDescription;
    Severity severity;

public:
    // Constructor
    MedicalCondition();
    MedicalCondition(const std::string& symptomDescription, Severity severity);
    
    // Destructor
    ~MedicalCondition();

    // Getters
    std::string getSymptomDescription() const;
    Severity getSeverity() const;
    std::string getSeverityString() const;

    // Setters
    void setSymptomDescription(const std::string& symptomDescription);
    void setSeverity(Severity severity);

    // Display medical condition
    void display() const;
};

#endif // MEDICALCONDITION_H
