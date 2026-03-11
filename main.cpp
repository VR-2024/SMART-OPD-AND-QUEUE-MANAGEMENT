#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "Patient.h"
#include "MedicalCondition.h"
#include "Token.h"
#include "QueueManager.h"
#include "DoctorPanel.h"

// Function declarations
void displayMainMenu();
void displayDoctorMenu();
void clearInputBuffer();
void registerPatient(QueueManager& queueManager);
void displayQueue(QueueManager& queueManager);
void callNextPatient(QueueManager& queueManager);
void checkPatientStatus(QueueManager& queueManager);
void doctorPanelInterface(QueueManager& queueManager);
void displaySkippedPatients(QueueManager& queueManager);
void clearScreen();

int main() {
    QueueManager queueManager;
    int choice;

    // clearScreen(); // Commented out to test
    std::cout << "================================================================\n";
    std::cout << "                    SMARTOPD TERMINAL                           \n";
    std::cout << "              Hospital OPD Queue Management                     \n";
    std::cout << "                     Terminal Interface                         \n";
    std::cout << "================================================================\n\n";

    do {
        displayMainMenu();
        std::cout << "Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "\nInvalid input! Please enter a number.\n\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                registerPatient(queueManager);
                break;
            case 2:
                checkPatientStatus(queueManager);
                break;
            case 3:
                displayQueue(queueManager);
                break;
            case 4:
                callNextPatient(queueManager);
                break;
            case 5:
                doctorPanelInterface(queueManager);
                break;
            case 6:
                {
                    int nextToken = queueManager.getNextTokenNumber();
                    std::cout << "\n========================================\n";
                    std::cout << "          Next Token Number            \n";
                    std::cout << "========================================\n";
                    std::cout << "              #" << std::setfill('0') << std::setw(3) << nextToken << "                  \n";
                    std::cout << "========================================\n\n";
                }
                break;
            case 7:
                queueManager.clearQueue();
                std::cout << "\nQueue cleared successfully!\n\n";
                break;
            case 8:
                std::cout << "\n========================================\n";
                std::cout << "     Thank you for using SmartOPD!     \n";
                std::cout << "          Have a great day!            \n";
                std::cout << "========================================\n";
                break;
            default:
                std::cout << "\nInvalid choice! Please try again.\n\n";
        }
        
        if (choice != 8) {
            std::cout << "Press Enter to continue...";
            clearInputBuffer();
            std::cin.get();
        }
    } while (choice != 8);

    return 0;
}

// Display main menu
void displayMainMenu() {
    std::cout << "================================================================\n";
    std::cout << "                         MAIN MENU                             \n";
    std::cout << "================================================================\n";
    std::cout << "  1. Register New Patient                                      \n";
    std::cout << "  2. Check Patient Status                                      \n";
    std::cout << "  3. Display Current Queue                                     \n";
    std::cout << "  4. Call Next Patient                                         \n";
    std::cout << "  5. Doctor Panel                                              \n";
    std::cout << "  6. View Next Token Number                                    \n";
    std::cout << "  7. Clear Queue                                               \n";
    std::cout << "  8. Exit                                                      \n";
    std::cout << "================================================================\n";
}

// Display doctor menu
void displayDoctorMenu() {
    std::cout << "================================================================\n";
    std::cout << "                       DOCTOR PANEL                            \n";
    std::cout << "================================================================\n";
    std::cout << "  1. View Current Queue                                        \n";
    std::cout << "  2. Move Patient Position                                     \n";
    std::cout << "  3. Skip Patient                                              \n";
    std::cout << "  4. Restore Skipped Patient                                   \n";
    std::cout << "  5. View Skipped Patients                                     \n";
    std::cout << "  6. Pause/Resume Queue                                        \n";
    std::cout << "  7. Back to Main Menu                                         \n";
    std::cout << "================================================================\n";
}

// Clear screen function
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Clear input buffer
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Register a new patient
void registerPatient(QueueManager& queueManager) {
    std::string name, symptomDescription;
    int age;
    int severityChoice;
    Severity severity;

    std::cout << "\n================================================================\n";
    std::cout << "                    REGISTER NEW PATIENT                       \n";
    std::cout << "================================================================\n\n";

    std::cout << "Enter Patient Name: ";
    clearInputBuffer();
    std::getline(std::cin, name);

    std::cout << "Enter Age: ";
    while (!(std::cin >> age) || age <= 0 || age > 150) {
        std::cout << "Invalid age! Please enter a valid age (1-150): ";
        clearInputBuffer();
    }

    std::cout << "Enter Symptom Description: ";
    clearInputBuffer();
    std::getline(std::cin, symptomDescription);

    std::cout << "\nSelect Severity Level:\n";
    std::cout << "   1. Low\n";
    std::cout << "   2. Medium\n";
    std::cout << "   3. High\n";
    std::cout << "Enter choice (1-3): ";
    
    while (!(std::cin >> severityChoice) || severityChoice < 1 || severityChoice > 3) {
        std::cout << "Invalid choice! Please enter 1, 2, or 3: ";
        clearInputBuffer();
    }

    switch (severityChoice) {
        case 1: severity = Severity::LOW; break;
        case 2: severity = Severity::MEDIUM; break;
        case 3: severity = Severity::HIGH; break;
        default: severity = Severity::LOW;
    }

    MedicalCondition medicalCondition(symptomDescription, severity);
    Patient patient = queueManager.registerPatient(name, age, medicalCondition);

    std::cout << "\n================================================================\n";
    std::cout << "                 REGISTRATION SUCCESSFUL!                      \n";
    std::cout << "================================================================\n";
    std::cout << "Token Number: #" << std::setfill('0') << std::setw(3) << patient.getTokenNumber() << "\n";
    std::cout << "Name: " << patient.getName() << "\n";
    std::cout << "Age: " << patient.getAge() << "\n";
    std::cout << "Priority: " << patient.getPriorityString() << "\n";
    std::cout << "Reason: " << patient.getPriorityReason() << "\n";
    std::cout << "================================================================\n";
    std::cout << "Note: Final priority will be decided by the doctor\n\n";
}

// Display current queue
void displayQueue(QueueManager& queueManager) {
    std::vector<Patient> allPatients = queueManager.getAllPatients();
    
    if (allPatients.empty()) {
        std::cout << "\n================================================================\n";
        std::cout << "                    QUEUE IS EMPTY!                            \n";
        std::cout << "                No patients waiting                            \n";
        std::cout << "================================================================\n\n";
        return;
    }

    std::cout << "\n================================================================\n";
    std::cout << "                     CURRENT OPD QUEUE                         \n";
    std::cout << "================================================================\n";
    std::cout << "Total patients in queue: " << allPatients.size() << "\n";
    
    if (queueManager.isPausedState()) {
        std::cout << "Status: PAUSED\n";
    } else {
        std::cout << "Status: ACTIVE\n";
    }
    
    std::cout << "================================================================\n\n";

    // Display patients in order (already sorted by priority)
    for (size_t i = 0; i < allPatients.size(); i++) {
        std::string priorityIcon = "[NORMAL]"; 
        if (allPatients[i].getPriorityString() == "URGENT") priorityIcon = "[URGENT]";
        if (allPatients[i].getPriorityString() == "EMERGENCY") priorityIcon = "[EMERGENCY]";
        
        std::cout << "Queue Position #" << (i + 1) << " " << priorityIcon << ":\n";
        allPatients[i].display();
    }
}

// Call next patient (highest priority first)
void callNextPatient(QueueManager& queueManager) {
    if (queueManager.isPausedState()) {
        std::cout << "\nQueue is currently PAUSED. Please resume to call patients.\n\n";
        return;
    }
    
    Patient* nextPatient = queueManager.callNextPatient();
    
    if (nextPatient != nullptr) {
        std::cout << "\n================================================================\n";
        std::cout << "                    NOW CALLING PATIENT                        \n";
        std::cout << "================================================================\n";
        std::cout << "                                                              \n";
        std::cout << "                    TOKEN #" << std::setfill('0') << std::setw(3) << nextPatient->getTokenNumber() << "                           \n";
        std::cout << "                                                              \n";
        std::cout << "Name: " << nextPatient->getName() << "\n";
        std::cout << "Age: " << nextPatient->getAge() << "\n";
        std::cout << "Priority: " << nextPatient->getPriorityString() << "\n";
        std::cout << "                                                              \n";
        std::cout << "          Please proceed to consultation room                 \n";
        std::cout << "                                                              \n";
        std::cout << "================================================================\n\n";
        
        delete nextPatient;
        nextPatient = nullptr;
    }
}

// Check patient status by token number
void checkPatientStatus(QueueManager& queueManager) {
    int tokenNumber;
    
    std::cout << "\n================================================================\n";
    std::cout << "                    CHECK PATIENT STATUS                       \n";
    std::cout << "================================================================\n\n";
    
    std::cout << "Enter Token Number: ";
    if (!(std::cin >> tokenNumber)) {
        std::cout << "Invalid token number!\n\n";
        clearInputBuffer();
        return;
    }
    
    if (queueManager.patientExists(tokenNumber)) {
        // Find patient position in queue
        std::vector<Patient> allPatients = queueManager.getAllPatients();
        for (size_t i = 0; i < allPatients.size(); i++) {
            if (allPatients[i].getTokenNumber() == tokenNumber) {
                std::cout << "\n================================================================\n";
                std::cout << "                      PATIENT STATUS                           \n";
                std::cout << "================================================================\n";
                std::cout << "Token: #" << std::setfill('0') << std::setw(3) << tokenNumber << "\n";
                std::cout << "Position in Queue: " << (i + 1) << "\n";
                std::cout << "Patients Ahead: " << i << "\n";
                std::cout << "Estimated Wait: " << (i * 10) << " minutes\n";
                std::cout << "Status: WAITING\n";
                std::cout << "================================================================\n\n";
                return;
            }
        }
    }
    
    // Check if patient is in skipped list
    std::vector<Patient> skippedPatients = queueManager.getSkippedPatients();
    for (const auto& patient : skippedPatients) {
        if (patient.getTokenNumber() == tokenNumber) {
            std::cout << "\n================================================================\n";
            std::cout << "                      PATIENT STATUS                           \n";
            std::cout << "================================================================\n";
            std::cout << "Token: #" << std::setfill('0') << std::setw(3) << tokenNumber << "\n";
            std::cout << "Status: SKIPPED\n";
            std::cout << "Note: Please check with reception\n";
            std::cout << "================================================================\n\n";
            return;
        }
    }
    
    std::cout << "\nToken #" << tokenNumber << " not found in queue or may have been served.\n\n";
}

// Doctor panel interface
void doctorPanelInterface(QueueManager& queueManager) {
    DoctorPanel doctorPanel(&queueManager);
    int choice;
    
    do {
        std::cout << "\n";
        displayDoctorMenu();
        std::cout << "Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "\nInvalid input! Please enter a number.\n\n";
            clearInputBuffer();
            continue;
        }
        
        switch (choice) {
            case 1:
                displayQueue(queueManager);
                break;
            case 2:
                {
                    int tokenNumber, newPosition;
                    std::cout << "\nEnter Token Number to move: ";
                    if (std::cin >> tokenNumber) {
                        std::cout << "Enter new position: ";
                        if (std::cin >> newPosition) {
                            if (queueManager.movePatientPosition(tokenNumber, newPosition)) {
                                std::cout << "Patient moved successfully!\n";
                            } else {
                                std::cout << "Failed to move patient.\n";
                            }
                        }
                    }
                }
                break;
            case 3:
                {
                    int tokenNumber;
                    std::cout << "\nEnter Token Number to skip: ";
                    if (std::cin >> tokenNumber) {
                        if (queueManager.skipPatient(tokenNumber)) {
                            std::cout << "Patient skipped successfully!\n";
                        } else {
                            std::cout << "Failed to skip patient.\n";
                        }
                    }
                }
                break;
            case 4:
                {
                    int tokenNumber;
                    std::cout << "\nEnter Token Number to restore: ";
                    if (std::cin >> tokenNumber) {
                        if (queueManager.restorePatient(tokenNumber)) {
                            std::cout << "Patient restored successfully!\n";
                        } else {
                            std::cout << "Failed to restore patient.\n";
                        }
                    }
                }
                break;
            case 5:
                displaySkippedPatients(queueManager);
                break;
            case 6:
                {
                    if (queueManager.isPausedState()) {
                        queueManager.resume();
                        std::cout << "Queue resumed!\n";
                    } else {
                        queueManager.pause();
                        std::cout << "Queue paused!\n";
                    }
                }
                break;
            case 7:
                std::cout << "Returning to main menu...\n";
                break;
            default:
                std::cout << "\nInvalid choice! Please try again.\n";
        }
        
        if (choice != 7 && choice >= 1 && choice <= 6) {
            std::cout << "\nPress Enter to continue...";
            clearInputBuffer();
            std::cin.get();
        }
    } while (choice != 7);
}

// Display skipped patients
void displaySkippedPatients(QueueManager& queueManager) {
    std::vector<Patient> skippedPatients = queueManager.getSkippedPatients();
    
    if (skippedPatients.empty()) {
        std::cout << "\n================================================================\n";
        std::cout << "                   NO SKIPPED PATIENTS                         \n";
        std::cout << "================================================================\n\n";
        return;
    }
    
    std::cout << "\n================================================================\n";
    std::cout << "                     SKIPPED PATIENTS                          \n";
    std::cout << "================================================================\n";
    std::cout << "Total skipped patients: " << skippedPatients.size() << "\n";
    std::cout << "================================================================\n\n";
    
    for (size_t i = 0; i < skippedPatients.size(); i++) {
        std::cout << "Skipped Patient #" << (i + 1) << ":\n";
        skippedPatients[i].display();
    }
}