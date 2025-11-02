#include <iostream>
#include <string>

using namespace std;

// --- Data Structure Definition (Course Node) ---

// This struct defines what information we store for ONE subject.
struct CourseNode {
    string courseName;
    int marks; 
    
    // CRITICAL POINTER: This points to the memory address of the NEXT subject.
    CourseNode* next;
    
    // We remove the complex constructor. We will set the data manually.
};

// --- Global Pointers ---
// 'head' always points to the STARTING subject in our list.
CourseNode* head = nullptr;

// --- Function Prototypes ---
// Helper function to add the node to the list (used internally)
void _addNode(string name, int marks); 
void displayMenu();
void addCourseUserPrompt(); // Renamed to clearly indicate user interaction
void viewSummary();
void cleanupMemory();

// --- Main Program ---
int main() {
    int choice;

    cout << "Marks Anyaliser for my iet collegues" << endl;
    cout << "To improve their further marks in upcoming exams" << endl;

    // Hardcode initial courses for demonstration purposes
    
    do {
        displayMenu();
        cout << "Enter your choice: ";
        // Simple input (no complex error checks)
        cin >> choice;
        
        // Basic check using IF statement
        if (cin.fail() || choice < 1 || choice > 3) {
            cout << "\nInvalid choice. Please try again." << endl;
            // Clear buffer using simple I/O operations
            cin.clear();
            cin.ignore(10000, '\n');
            continue; 
        }

        switch (choice) {
            case 1: 
                addCourseUserPrompt(); // Call the user-facing function
                break;
            case 2:
                viewSummary();
                break;
            case 3:
                cout << "\nExiting Program. Cleaning up memory..." << endl;
                break;
        }
    } while (choice != 3); // Relational Operator !=

    // CRITICAL: Ensure memory is freed before program ends!
    cleanupMemory();

    return 0;
}


// --- Function Definitions ---

void displayMenu() {
    cout << "\n=========================================" << endl;
    cout << "1. Add New Subject & Marks" << endl;
    cout << "2. View Your Performance Summary " << endl;
    cout << "3. Exit & Cleanup " << endl;
    cout << "=========================================" << endl;
}

/**
 * Helper function: Creates a new CourseNode using 'new' and links it to the end of the list.
 */
void _addNode(string name, int marks) { 
    // 1. Allocate memory dynamically using 'new'. 'newNode' holds the address.
    // This is the dynamic part!
    CourseNode* newNode = new CourseNode; 
    
    // 2. Assign values manually (simple assignment operator =)
    newNode->courseName = name;
    newNode->marks = marks;
    newNode->next = nullptr; 

    if (head == nullptr) {
        // Case 1: List is empty. newNode becomes the head.
        // Uses: Assignment operator =
        head = newNode;
    } else {
        // Case 2: List is not empty. Find the last node.
        CourseNode* current = head;
        
        // Loop until 'current->next' is nullptr (meaning 'current' is the last node).
        while (current->next != nullptr) {
            // Move pointer forward
            // Uses: Assignment operator = and arrow operator ->
            current = current->next; 
        }
        
        // Update the last node's 'next' pointer to point to the new node.
        // Uses: Assignment operator = and arrow operator ->
        current->next = newNode;
    }
}

/**
 * Handles user input and calls the helper function to add the node.
 */
void addCourseUserPrompt() {
    string name;
    int marks;

    // --- Input from user ---
    cout << "\n--- Add New Subject ---" << endl;
    cout << "Enter Subject Name: ";
    cin.ignore(10000, '\n'); 
    getline(cin, name);
    cout << "Enter Subject Marks (0-100): ";
    cin >> marks;
    
    if (cin.fail() || marks < 0 || marks > 100) {
        cout << "Error: Invalid marks entered. Subject not added." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    
    // Call the core logic function
    _addNode(name, marks);
    cout << "Subject '" << name << "' added successfully!" << endl;
}


/**
 * Traverses the Linked List and performs performance analysis.
 */
void viewSummary() {
    if (head == nullptr) {
        cout << "\nNo subjects added yet!" << endl;
        return;
    }
    
    cout << "\n--- Your Current Subject Performance ---" << endl;
    
    int courseCount = 0;
    int totalMarksSum = 0; 
    
    // Start traversal from the head pointer.
    CourseNode* current = head;

    // 1. First Pass: Display List and Calculate Total Marks
    cout << "\n[All Subjects:]" << endl;
    while (current != nullptr) {
        // Access data using the arrow operator (->)
        cout << "- " << current->courseName 
             << " - Marks: " 
             << current->marks << endl; 
             
        totalMarksSum += current->marks; // Arithmetic Operator +
        courseCount++;
        
        // Move the pointer to the address of the next subject.
        current = current->next;
    }
    
    // Calculate Average
    double averageMark = 0.0;
    if (courseCount > 0) {
        averageMark = (double)totalMarksSum / courseCount; // Division Operator / and simple cast
    }
    
    cout << "\n-----------------------------------------" << endl;
    cout << "Total Subjects added : " << courseCount << endl;
    cout << "you scored average Mark: " << averageMark << "%" << endl; 
    
    // 2. Second Pass: Perform Analysis and Categorization
    cout << "\nPERFORMANCE ANALYSIS (MARKS):" << endl;
    
    // Category 1: Excellent (Uses Relational Operator >)
    cout << "\n[1] EXCELLENT (Above 85% - Your Strengths):" << endl;
    current = head;
    while (current != nullptr) {
        if (current->marks > 85) {
            cout << "  -> " << current->courseName << " (" << current->marks << "%)" << endl;
        }
        current = current->next;
    }

    // Category 2: Good (Uses Relational Operators >= and <=)
    cout << "\n[2] GOOD (70% - 85% - Solid Performance):" << endl;
    current = head;
    while (current != nullptr) {
        if (current->marks >= 70 && current->marks <= 85) { // Logical Operator &&
            cout << "  -> " << current->courseName << " (" << current->marks << "%)" << endl;
        }
        current = current->next;
    }
    
    // Category 3: Needs Improvement (50% - 69%)
    cout << "\n[3]  YOU NEEDS IMPROVEMENT (50% - 69% - Focus Areas):" << endl;
    current = head;
    while (current != nullptr) {
        if (current->marks >= 50 && current->marks <= 69) {
            cout << "  -> " << current->courseName << " (" << current->marks << "%)" << endl;
        }
        current = current->next;
    }

    // Category 4: Critical Attention (Below 50%)
    cout << "\n[4] YOU TO WORK AND FOCUS ON THIS SUBJECT TO SCORE GOOD MARKS  (Below 50% - Urgent Review):" << endl;
    current = head;
    while (current != nullptr) {
        if (current->marks < 50) {
            cout << "  -> " << current->courseName << " (" << current->marks << "%)" << endl;
        }
        current = current->next;
    }
    
    cout << "-----------------------------------------" << endl;
}

/**
 * Frees all memory allocated on the heap using 'new'.
 * This is crucial for demonstrating proper memory management.
 */
void cleanupMemory() {
    CourseNode* current = head;
    
    while (current != nullptr) {
        // 1. Store the address of the next node before deleting the current one.
        CourseNode* nextNode = current->next;
        
        // 2. Delete the memory pointed to by 'current'.
        // Uses: delete operator
        delete current;
        
        // 3. Move 'current' to the next saved address.
        current = nextNode;
    }
    
    head = nullptr; // Reset the head pointer
    cout << "[Memory cleanup successful.]" << endl;
}
