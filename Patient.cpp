#include "Patient.h"
#include <iostream>
#include <sstream>

// Default Constructor
Patient::Patient() : name(""), age(0), medicalCondition(), tokenNumber(0), priority(PriorityLevel::NORMAL), priorityReason("") {
}

// Parameterized Constructor
Patient::Patient(const std::string& name, int age, const MedicalCondition& medicalCondition, int tokenNumber)
    : name(name), age(age), medicalCondition(medicalCondition), tokenNumber(tokenNumber), priority(PriorityLevel::NORMAL), priorityReason("") {
}

// Destructor
Patient::~Patient() {
}

// Getters
std::string Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

MedicalCondition Patient::getMedicalCondition() const {
    return medicalCondition;
}

int Patient::getTokenNumber() const {
    return tokenNumber;
}

PriorityLevel Patient::getPriority() const {
    return priority;
}

std::string Patient::getPriorityString() const {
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

std::string Patient::getPriorityReason() const {
    return priorityReason;
}

// Setters
void Patient::setName(const std::string& name) {
    this->name = name;
}

void Patient::setAge(int age) {
    this->age = age;
}

void Patient::setMedicalCondition(const MedicalCondition& medicalCondition) {
    this->medicalCondition = medicalCondition;
}

void Patient::setTokenNumber(int tokenNumber) {
    this->tokenNumber = tokenNumber;
}

void Patient::setPriority(PriorityLevel priority) {
    this->priority = priority;
}

void Patient::setPriorityReason(const std::string& reason) {
    this->priorityReason = reason;
}

// Display patient information
void Patient::display() const {
    std::cout << "----------------------------------------\n";
    std::cout << "Token Number: " << tokenNumber << "\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Age: " << age << "\n";
    std::cout << "Medical Condition:\n";
    medicalCondition.display();
    std::cout << "Priority Level: " << getPriorityString() << "\n";
    if (!priorityReason.empty()) {
        std::cout << "Priority Reason: " << priorityReason << "\n";
    }
    std::cout << "----------------------------------------\n";
}
