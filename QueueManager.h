#ifndef QUEUEMANAGER_H
#define QUEUEMANAGER_H

#include <vector>
#include <string>
#include <algorithm>
#include "Patient.h"
#include "MedicalCondition.h"
#include "PriorityEvaluator.h"
#include "PriorityLevel.h"
#include "Token.h"

class DoctorPanel;

class QueueManager {
private:
    std::vector<Patient> patientQueue;
    std::vector<Patient> skippedPatients;
    Token token;
    PriorityEvaluator priorityEvaluator;
    bool isPaused;

public:
    // Constructor
    QueueManager();
    
    // Destructor
    ~QueueManager();

    // Register a new patient and add to queue
    Patient registerPatient(const std::string& name, int age, const MedicalCondition& medicalCondition);

    // Generate token automatically
    int generateToken();

    // Add patient to queue (with priority sorting)
    void addToQueue(const Patient& patient);

    // Display current queue
    void displayQueue() const;

    // Call next patient (highest priority first)
    Patient* callNextPatient();

    // Get queue size
    int getQueueSize() const;

    // Check if queue is empty
    bool isEmpty() const;

    // Clear the queue
    void clearQueue();

    // Get next token number without generating
    int getNextTokenNumber() const;

    // Check if patient exists
    bool patientExists(int tokenNumber) const;

    // Move patient to a new position
    bool movePatientPosition(int tokenNumber, int newPosition);

    // Skip a patient (remove from queue but keep record)
    bool skipPatient(int tokenNumber);

    // Restore a skipped patient
    bool restorePatient(int tokenNumber);

    // Get skipped patients
    std::vector<Patient> getSkippedPatients() const;

    // Get all patients (including skipped)
    std::vector<Patient> getAllPatients() const;

    // Pause/Resume
    void pause();
    void resume();
    bool isPausedState() const;

private:
    // Sort patients by priority (emergency -> urgent -> normal)
    void sortByPriority();
};

#endif // QUEUEMANAGER_H
