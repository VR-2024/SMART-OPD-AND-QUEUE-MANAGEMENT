# SmartOPD Terminal - Hospital Queue Management System

A comprehensive terminal-based hospital OPD (Outpatient Department) queue management system with intelligent priority-based patient handling.

## Features

### 🏥 Core Functionality
- **Patient Registration** - Register new patients with automatic token generation
- **Smart Priority System** - Automatic priority assignment based on age and symptoms
- **Real-time Queue Management** - Live queue updates and patient tracking
- **Patient Status Check** - Check queue position and estimated wait time by token number

### 👨‍⚕️ Doctor Panel
- **Queue Management** - View and manage the current patient queue
- **Patient Repositioning** - Move patients to different positions in the queue
- **Skip/Restore Patients** - Skip patients temporarily and restore them later
- **Pause/Resume Queue** - Control queue operations during breaks
- **Skipped Patient Tracking** - View and manage skipped patients

### 🎯 Priority System
The system automatically evaluates patient priority based on:

- **🔴 EMERGENCY**: 
  - Chest pain, breathing difficulty, severe bleeding
  - Stroke, unconscious, severe burns, poisoning
  - Cardiac arrest, seizures

- **🟡 URGENT**: 
  - High fever, severe pain, fractures
  - Elderly patients (>65) or children (<5) with symptoms
  - Headache, dizziness, vomiting, infections

- **🟢 NORMAL**: 
  - Routine checkups and minor symptoms

## How to Run

### Option 1: Using Batch File (Recommended)
```bash
run_smartopd.bat
```

### Option 2: Direct Execution
```bash
OPD_System_v4.exe
```

## Menu Options

### Main Menu
1. 👤 **Register New Patient** - Add patients to the queue
2. 🔍 **Check Patient Status** - Look up queue position by token
3. 📋 **Display Current Queue** - View all waiting patients
4. 📢 **Call Next Patient** - Call the next patient for consultation
5. 👨‍⚕️ **Doctor Panel** - Access administrative functions
6. 🎫 **View Next Token Number** - See the next available token
7. 🗑️ **Clear Queue** - Remove all patients from queue
8. 🚪 **Exit** - Close the application

### Doctor Panel
1. 📋 **View Current Queue** - Display all patients with priorities
2. ⬆️ **Move Patient Position** - Reorder patients in the queue
3. ⏭️ **Skip Patient** - Temporarily skip a patient
4. 🔄 **Restore Skipped Patient** - Bring back a skipped patient
5. 📝 **View Skipped Patients** - List all currently skipped patients
6. ⏸️ **Pause/Resume Queue** - Control queue operations
7. 🔙 **Back to Main Menu** - Return to main interface

## File Structure

```
SmartOPD/
├── main.cpp                 # Main application entry point
├── Patient.h/.cpp          # Patient class implementation
├── QueueManager.h/.cpp     # Queue management logic
├── DoctorPanel.h/.cpp      # Doctor panel functionality
├── MedicalCondition.h/.cpp # Medical condition handling
├── PriorityEvaluator.h/.cpp # Priority evaluation logic
├── Token.h/.cpp            # Token generation system
├── PriorityLevel.h         # Priority level definitions
├── OPD_System_v4.exe       # Compiled executable
├── run_smartopd.bat        # Batch file to run the application
└── README.md               # This file
```

## Usage Examples

### Registering a Patient
1. Select option 1 from main menu
2. Enter patient name (e.g., "John Doe")
3. Enter age (e.g., 45)
4. Describe symptoms (e.g., "chest pain and difficulty breathing")
5. Select severity level (1-Low, 2-Medium, 3-High)
6. System automatically assigns priority and token number

### Checking Patient Status
1. Select option 2 from main menu
2. Enter the token number (e.g., 5)
3. View position in queue and estimated wait time

### Doctor Panel Operations
1. Access doctor panel from main menu (option 5)
2. Use various tools to manage the queue:
   - Move urgent patients up in the queue
   - Skip patients who are not ready
   - Pause queue during breaks
   - Restore skipped patients when ready

## System Requirements

- Windows operating system
- Terminal/Command Prompt access
- No additional dependencies required

## Notes

- The system maintains patient data in memory during runtime
- All queue operations are logged to the console
- Priority evaluation is automatic but can be overridden by medical staff
- The system supports unlimited patients (memory permitting)

## Support

For technical support or feature requests, please refer to the project documentation or contact the development team.

---

**SmartOPD Terminal** - Streamlining hospital queue management through intelligent automation.