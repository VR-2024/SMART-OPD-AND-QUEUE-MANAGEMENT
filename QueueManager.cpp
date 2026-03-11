#include "QueueManager.h"
#include "MedicalCondition.h"
#include "PriorityEvaluator.h"
#include <iostream>

// Constructor
QueueManager::QueueManager() : token(), priorityEvaluator(), isPaused(false) {
}

// Destructor
QueueManager::~QueueManager() {
}

// Register a new patient and add to queue
Patient QueueManager::registerPatient(const std::string& name, int age, const MedicalCondition& medicalCondition) {
    int tokenNum = generateToken();
    Patient patient(name, age, medicalCondition, tokenNum);
    
    // Evaluate priority
    PriorityLevel priority = priorityEvaluator.evaluatePriority(patient);
    std::string reason = priorityEvaluator.getEvaluationReason(patient);
    
    patient.setPriority(priority);
    patient.setPriorityReason(reason);
    
    addToQueue(patient);
    return patient;
}

// Generate token automatically
int QueueManager::generateToken() {
    return token.generateToken();
}

// Add patient to queue (with priority sorting)
void QueueManager::addToQueue(const Patient& patient) {
    patientQueue.push_back(patient);
    sortByPriority();
}

// Sort patients by priority (emergency -> urgent -> normal)
void QueueManager::sortByPriority() {
    std::sort(patientQueue.begin(), patientQueue.end(), [](const Patient& a, const Patient& b) {
        // Higher priority value should come first (EMERGENCY > URGENT > NORMAL)
        return static_cast<int>(a.getPriority()) > static_cast<int>(b.getPriority());
    });
}

// Display current queue
void QueueManager::displayQueue() const {
    if (patientQueue.empty()) {
        std::cout << "\n========================================\n";
        std::cout << "       OPD Queue is Empty!             \n";
        std::cout << "========================================\n\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "       Current OPD Queue               \n";
    std::cout << "========================================\n";
    std::cout << "Total patients in queue: " << patientQueue.size() << "\n\n";

    // Display patients in order (already sorted by priority)
    for (size_t i = 0; i < patientQueue.size(); i++) {
        std::cout << "Queue Position #" << (i + 1) << ":\n";
        patientQueue[i].display();
    }
}

// Call next patient (highest priority first)
Patient* QueueManager::callNextPatient() {
    if (patientQueue.empty()) {
        std::cout << "\n========================================\n";
        std::cout << "       No patients in queue!           \n";
        std::cout << "========================================\n\n";
        return nullptr;
    }

    Patient* nextPatient = new Patient(patientQueue.front());
    patientQueue.erase(patientQueue.begin());
    return nextPatient;
}

// Get queue size
int QueueManager::getQueueSize() const {
    return static_cast<int>(patientQueue.size());
}

// Check if queue is empty
bool QueueManager::isEmpty() const {
    return patientQueue.empty();
}

// Clear the queue
void QueueManager::clearQueue() {
    patientQueue.clear();
    std::cout << "\nQueue has been cleared!\n";
}

// Get next token number without generating
int QueueManager::getNextTokenNumber() const {
    return Token::getNextTokenNumber();
}

// Check if patient exists
bool QueueManager::patientExists(int tokenNumber) const {
    for (const auto& patient : patientQueue) {
        if (patient.getTokenNumber() == tokenNumber) {
            return true;
        }
    }
    return false;
}

// Move patient to a new position
bool QueueManager::movePatientPosition(int tokenNumber, int newPosition) {
    // Find patient
    int currentPos = -1;
    for (int i = 0; i < static_cast<int>(patientQueue.size()); i++) {
        if (patientQueue[i].getTokenNumber() == tokenNumber) {
            currentPos = i;
            break;
        }
    }

    if (currentPos == -1) {
        std::cout << "Patient not found in queue\n";
        return false;
    }

    // Adjust position (1-based to 0-based, clamp to valid range)
    if (newPosition < 1) newPosition = 1;
    if (newPosition > static_cast<int>(patientQueue.size())) newPosition = patientQueue.size();
    
    int targetPos = newPosition - 1;

    // Move patient
    Patient patient = patientQueue[currentPos];
    patientQueue.erase(patientQueue.begin() + currentPos);
    patientQueue.insert(patientQueue.begin() + targetPos, patient);

    std::cout << "Patient with token " << tokenNumber << " moved to position " << newPosition << "\n";
    return true;
}

// Skip a patient (remove from queue but keep record)
bool QueueManager::skipPatient(int tokenNumber) {
    for (auto it = patientQueue.begin(); it != patientQueue.end(); ++it) {
        if (it->getTokenNumber() == tokenNumber) {
            skippedPatients.push_back(*it);
            patientQueue.erase(it);
            std::cout << "Patient with token " << tokenNumber << " has been skipped\n";
            return true;
        }
    }
    std::cout << "Patient not found in queue\n";
    return false;
}

// Restore a skipped patient
bool QueueManager::restorePatient(int tokenNumber) {
    for (auto it = skippedPatients.begin(); it != skippedPatients.end(); ++it) {
        if (it->getTokenNumber() == tokenNumber) {
            Patient patient = *it;
            skippedPatients.erase(it);
            addToQueue(patient);
            std::cout << "Patient with token " << tokenNumber << " has been restored to queue\n";
            return true;
        }
    }
    std::cout << "Skipped patient not found\n";
    return false;
}

// Get skipped patients
std::vector<Patient> QueueManager::getSkippedPatients() const {
    return skippedPatients;
}

// Get all patients (including skipped)
std::vector<Patient> QueueManager::getAllPatients() const {
    return patientQueue;
}

// Pause
void QueueManager::pause() {
    isPaused = true;
    std::cout << "Queue has been paused\n";
}

// Resume
void QueueManager::resume() {
    isPaused = false;
    std::cout << "Queue has been resumed\n";
}

// Check if paused
bool QueueManager::isPausedState() const {
    return isPaused;
}
