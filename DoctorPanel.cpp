#include "DoctorPanel.h"
#include "QueueManager.h"
#include <iostream>

// Constructor
DoctorPanel::DoctorPanel(QueueManager* manager) : queueManager(manager), isPaused(false), doctorName("Dr. Default") {
}

// Destructor
DoctorPanel::~DoctorPanel() {
}

// View current queue
void DoctorPanel::viewQueue() const {
    if (queueManager) {
        queueManager->displayQueue();
    }
}

// Move patient to earlier position
bool DoctorPanel::movePatientUp(int tokenNumber, int newPosition) {
    if (!queueManager) {
        std::cout << "Error: Queue manager not connected\n";
        return false;
    }
    
    return queueManager->movePatientPosition(tokenNumber, newPosition);
}

// Skip a patient
bool DoctorPanel::skipPatient(int tokenNumber) {
    if (!queueManager) {
        std::cout << "Error: Queue manager not connected\n";
        return false;
    }

    // Check if patient exists in queue
    if (!queueManager->patientExists(tokenNumber)) {
        std::cout << "Error: Patient with token " << tokenNumber << " not found\n";
        return false;
    }

    // Add to skipped list
    skippedTokens.push_back(tokenNumber);
    std::cout << "Patient with token " << tokenNumber << " has been skipped\n";
    return true;
}

// Restore skipped patient
bool DoctorPanel::restoreSkippedPatient(int tokenNumber) {
    for (auto it = skippedTokens.begin(); it != skippedTokens.end(); ++it) {
        if (*it == tokenNumber) {
            skippedTokens.erase(it);
            
            // Move patient back to queue
            if (queueManager) {
                queueManager->restorePatient(tokenNumber);
            }
            
            std::cout << "Patient with token " << tokenNumber << " has been restored to queue\n";
            return true;
        }
    }
    std::cout << "Error: Skipped patient with token " << tokenNumber << " not found\n";
    return false;
}

// View skipped patients
std::vector<int> DoctorPanel::getSkippedTokens() const {
    return skippedTokens;
}

// Pause token calling
void DoctorPanel::pause() {
    isPaused = true;
    std::cout << "Token calling has been paused\n";
}

// Resume token calling
void DoctorPanel::resume() {
    isPaused = false;
    std::cout << "Token calling has been resumed\n";
}

// Check if paused
bool DoctorPanel::isTokenCallingPaused() const {
    return isPaused;
}

// Get doctor name
std::string DoctorPanel::getDoctorName() const {
    return doctorName;
}

// Set doctor name
void DoctorPanel::setDoctorName(const std::string& name) {
    doctorName = name;
}

// Get queue size
int DoctorPanel::getQueueSize() const {
    if (queueManager) {
        return queueManager->getQueueSize();
    }
    return 0;
}

// Clear all skipped patients
void DoctorPanel::clearSkippedPatients() {
    skippedTokens.clear();
    std::cout << "All skipped patients cleared\n";
}
