Cyber Threat and Alert Management System
========================================

Academic Data Structures and Algorithms (ADS) Project in C++

Project Files
-------------
- Alert.h                : Shared Alert structure and threat/severity helper functions
- AlertRecord.h/.cpp     : Module 1 - Alert Record Management (Singly Linked List)
- ThreatDetector.h/.cpp  : Module 2 - Threat Detection & Analysis (Hash Table with Separate Chaining, Sliding Window, Two Pointers)
- AlertQueue.h/.cpp      : Module 3 - Incoming Alert Queue (Linked-List Queue)
- ProcessingHistory.h/.cpp : Module 3 - Processing History (Manual Linked-List Stack)
- AlertPriority.h/.cpp   : Module 4 - Priority Management System (Max Heap / Priority Queue)
- AlertSearchTree.h/.cpp : Module 5 - Alert Search Index (Binary Search Tree)
- main.cpp               : Module 5 - System Integration & Console Menu
- README.txt             : Project overview and compilation instructions

Compilation Instructions (VS Code / Terminal using g++)
-------------------------------------------------------
1. Open the `CyberThreatManagement` folder in VS Code.
2. Open the Integrated Terminal (Ctrl + `).
3. Compile all source files together:
   g++ -Wall -Wextra main.cpp AlertRecord.cpp ThreatDetector.cpp AlertQueue.cpp ProcessingHistory.cpp AlertPriority.cpp AlertSearchTree.cpp -o CyberThreatManagement.exe
4. Run the program:
   On Windows PowerShell: .\CyberThreatManagement.exe
   On Command Prompt:     CyberThreatManagement.exe
   On Linux / macOS:      ./CyberThreatManagement.exe

Independent Module Compilation Check
------------------------------------
g++ -Wall -Wextra -c AlertRecord.cpp
g++ -Wall -Wextra -c ThreatDetector.cpp
g++ -Wall -Wextra -c AlertQueue.cpp
g++ -Wall -Wextra -c ProcessingHistory.cpp
g++ -Wall -Wextra -c AlertPriority.cpp
g++ -Wall -Wextra -c AlertSearchTree.cpp
g++ -Wall -Wextra -c main.cpp

Team Module Mapping
-------------------
- Module 1 (Alert Record Management)    : Singly Linked List
- Module 2 (Threat Detection)           : Hash Table (Separate Chaining), Sliding Window, Two Pointers
- Module 3 (Alert Processing System)    : Queue (Linked List), Stack (Manual Linked List)
- Module 4 (Priority Management System) : Max Heap, Priority Queue
- Module 5 (Search & Integration)       : Binary Search Tree (Search & Inorder Traversal), Menu Integration
