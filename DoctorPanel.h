#ifndef DOCTORPANEL_H
#define DOCTORPANEL_H

#include <string>
#include <vector>
#include "Patient.h"

class QueueManager;

class DoctorPanel {
private:
    QueueManager* queueManager;
    bool isPaused;
    std::string doctorName;
    std::vector<int> skippedTokens; // Track skipped patients

public:
    // Constructor
    DoctorPanel(QueueManager* manager);
    
    // Destructor
    ~DoctorPanel();

    // View current queue
    void viewQueue() const;

    // Move patient to earlier position
    bool movePatientUp(int tokenNumber, int newPosition);

    // Skip a patient
    bool skipPatient(int tokenNumber);

    // Restore skipped patient
    bool restoreSkippedPatient(int tokenNumber);

    // View skipped patients
    std::vector<int> getSkippedTokens() const;

    // Pause token calling
    void pause();
    
    // Resume token calling
    void resume();

    // Check if paused
    bool isTokenCallingPaused() const;

    // Get doctor name
    std::string getDoctorName() const;

    // Set doctor name
    void setDoctorName(const std::string& name);

    // Get queue size
    int getQueueSize() const;

    // Clear all skipped patients
    void clearSkippedPatients();
};

#endif // DOCTORPANEL_H
