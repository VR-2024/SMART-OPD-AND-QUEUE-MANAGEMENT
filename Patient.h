#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include "MedicalCondition.h"
#include "PriorityLevel.h"

class Patient {
private:
    std::string name;
    int age;
    MedicalCondition medicalCondition;
    int tokenNumber;
    PriorityLevel priority;
    std::string priorityReason;

public:
    // Constructor
    Patient();
    Patient(const std::string& name, int age, const MedicalCondition& medicalCondition, int tokenNumber);
    
    // Destructor
    ~Patient();

    // Getters
    std::string getName() const;
    int getAge() const;
    MedicalCondition getMedicalCondition() const;
    int getTokenNumber() const;
    PriorityLevel getPriority() const;
    std::string getPriorityString() const;
    std::string getPriorityReason() const;

    // Setters
    void setName(const std::string& name);
    void setAge(int age);
    void setMedicalCondition(const MedicalCondition& medicalCondition);
    void setTokenNumber(int tokenNumber);
    void setPriority(PriorityLevel priority);
    void setPriorityReason(const std::string& reason);

    // Display patient information
    void display() const;
};

#endif // PATIENT_H
