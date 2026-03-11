# SmartOPD Project Report

## 1. Project Overview
SmartOPD is an intelligent Hospital Outpatient Department (OPD) Queue and Token Management System. It is designed to streamline the patient registration process, automate priority-based queueing, and provide real-time updates to both patients and medical staff.

The system combines a performant C++ backend for complex logic with a modern Node.js web interface for accessibility and ease of use.

## 2. Technology Stack
The project leverages a robust multi-tier architecture:

*   **Backend (Core Logic):** C++ (C++11/14)
    *   Used for high-performance queue management, priority evaluation, and data structures.
*   **Web Server (Integration):** Node.js & Express.js
    *   Acts as a bridge between the C++ core and the user interface.
    *   Handles RESTful API endpoints for registration, queue status, and doctor controls.
*   **Frontend (User Interface):** HTML5, Vanilla CSS, and JavaScript
    *   Provides a premium, responsive dashboard for patients and doctors.
*   **Inter-process Communication:** Child Process spawning (`child_process.spawn`)
    *   Allows the Node.js server to execute the C++ engine and process its results.

## 3. Implementation Details

### C++ Core Components
*   **QueueManager:** The central engine that manages patient lists, sorting them dynamically based on priority.
*   **PriorityEvaluator:** An intelligent module that analyzes patient age and symptom descriptions to automatically assign priority levels (NORMAL, URGENT, EMERGENCY).
*   **DoctorPanel:** A specialized interface module allowing medical staff to override the queue, skip patients, or restore them.

### Node.js API
*   **Real-time Monitoring:** Endpoints provide live updates on current token service and estimated wait times.
*   **Cross-Platform Accessibility:** The REST API allows the system to be accessed from any device on the network.

## 4. Project File Index
A complete list of files implemented in the SmartOPD system:

### C++ Backend Files
*   **main.cpp**: The entry point of the application; manages the main menu and orchestrates patient registration and queue calling.
*   **Patient.h/cpp**: Defines the logic for the Patient class, encapsulating demographic data, tokens, and priority status.
*   **MedicalCondition.h/cpp**: Handles symptom descriptions and severity levels assigned during registration.
*   **QueueManager.h/cpp**: The core engine responsible for storing the patient queue and sorting it by priority.
*   **PriorityEvaluator.h/cpp**: Contains the logic for automatic priority assignment based on age and symptoms.
*   **DoctorPanel.h/cpp**: Provides administrative functions for medical staff to manage the queue manually.
*   **Token.h/cpp**: Manages the generation and tracking of patient token numbers.
*   **PriorityLevel.h**: Defines the enumeration for NORMAL, URGENT, and EMERGENCY levels.

### Web & Integration Files
*   **index.html**: The interactive web dashboard providing a premium visual interface for patients and doctors.
*   **server.js**: The Node.js Express server that manages API routes and bridges the web interface with the C++ core.
*   **package.json**: Defines the Node.js project dependencies and configuration.

### Documentation & Tools
*   **SmartOPD_Project_Report.md**: The source documentation file containing detailed project information.
*   **generate_docx.py**: A specialized Python utility that converts the project documentation into professional Word format.

## 5. Object-Oriented Programming (OOP) Concepts Used
The C++ backend is built using strict OOP principles to ensure maintainability and scalability:

### A. Encapsulation
Each entity in the system (Patient, Token, MedicalCondition) is encapsulated within its own class. Data members are kept private, and access is provided through public getters and setters. This protects the internal state of objects.
*Example:* `Patient` class privatizes `name`, `age`, and `tokenNumber`.

### B. Composition
The system uses "has-a" relationships to build complex objects from simpler ones.
*Example:* The `Patient` class **has a** `MedicalCondition` object. The `QueueManager` class **has a** `PriorityEvaluator` and a list of `Patient` objects.

### C. Abstraction
Complexity is hidden from the user of the class. For instance, the `QueueManager` provides a simple `registerPatient` method, hiding the complex sorting and token generation logic that happens internally.

### D. Separation of Concerns
Classes are designed with a single responsibility:
*   `PriorityEvaluator` only handles evaluation logic.
*   `QueueManager` only handles list management.
*   `DoctorPanel` only handles administrative controls.

## 5. How to Run the Project
Follow these steps to set up and execute the SmartOPD system on your local machine:

### Prerequisites
*   **C++ Compiler**: GCC/MinGW or MSVC (for building the core logic).
*   **Node.js**: Installed on your system (to run the web server).
*   **Web Browser**: Any modern browser (Chrome, Edge, Firefox).

### Step-by-Step Execution
1.  **Extract the Files**: Ensure all project files are in a single directory.
2.  **Compile C++ Backend (Optional)**:
    *   Open a terminal and run: `g++ main.cpp Patient.cpp MedicalCondition.cpp QueueManager.cpp PriorityEvaluator.cpp DoctorPanel.cpp Token.cpp -o OPD_System.exe`
    *   Ensure the generated `.exe` name matches the `EXE_PATH` in `server.js`.
3.  **Install Node.js Dependencies**:
    *   Open a terminal in the project directory.
    *   Run: `npm install` (to install Express, CORS, etc.).
4.  **Start the API Server**:
    *   Run: `node server.js`
    *   The server will start at `http://localhost:3000`.
5.  **Access the Dashboard**:
    *   Open `index.html` directly in your browser or serve it via a local web server tool.
    *   The dashboard will connect to the API server and bring the system to life.

## 6. Team Roles & Work Distribution
To ensure efficient development, the project work is divided into specialized roles. The C++ core development is distributed among 5 team members, with additional specialized roles for the web layer.

### C++ Core Development (5 Members)
*   **Member 1: Patient Data Architect**
    *   *Modules:* `Patient.h/cpp`, `MedicalCondition.h/cpp`, `Token.h/cpp`
    *   *Responsibility:* Designing core data structures, ensuring data encapsulation, and implementing validation logic for patient profiles.
*   **Member 2: Queue Systems Engineer**
    *   *Modules:* `QueueManager.h/cpp`
    *   *Responsibility:* Implementing high-performance queueing logic, dynamic sorting algorithms, and managing the active patient pool.
*   **Member 3: Intelligence Specialist**
    *   *Modules:* `PriorityEvaluator.h/cpp`, `PriorityLevel.h`
    *   *Responsibility:* Developing the rule-based logic for symptom analysis, keyword detection, and age-based priority calculations.
*   **Member 4: Admin Interface Developer**
    *   *Modules:* `DoctorPanel.h/cpp`
    *   *Responsibility:* Creating specialized administrative controls for doctors, including manual overrides, skipping patients, and queue restoration functionalities.
*   **Member 5: Core Integration Lead**
    *   *Modules:* `main.cpp`
    *   *Responsibility:* Orchestrating the system bootstrap process, managing the command-line interface, and ensuring seamless communication between all C++ modules.

### Web & Integration Layer
*   **Frontend Developer**
    *   *Modules:* `index.html`, UI/UX Design, Client-side JavaScript
    *   *Responsibility:* Building the responsive glassmorphism dashboard, handling real-time UI updates, and managing user interactions.
*   **Backend Integration Engineer**
    *   *Modules:* `server.js`
    *   *Responsibility:* Developing the RESTful API, configuring Express.js, and implementing the child-process bridge to execute C++ logic from the web server.

## 6. Why We Used These Technologies
*   **C++:** Chosen for its speed and efficient memory management, which is critical for real-time queueing systems handling life-critical priorities.
*   **Node.js:** Selected for its non-blocking I/O and ease of building web APIs, making it perfect for handling concurrent patient requests.
*   **OOP:** Used to create a modular codebase that can be easily extended (e.g., adding a database layer or integration with hospital EHR systems).

---
*Created by SmartOPD Documentation Generator v4*
