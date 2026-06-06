#include <iostream>
#include <fstream>
#include <cstring>  // Kept only for strcmp() to search roll numbers

using namespace std;

// Entity Structure
struct Student {
    char rollNo[15];
    char name[50];
    float mid;
    float final_exam;
    float assignment;
    float total;
    char grade; // Simplified: changed from char array to a single char
};

// Global Array and Counter
Student students[100];
int studentCount = 0;

// Function Prototypes
void enterOrUpdateMarks();
void viewStudentResult();
void viewClassSummary();
void bubbleSortDescending();
void calculateGrade(Student &s);
void saveToFile();
void loadFromFile();

int main() {
    // Load existing records right when the program starts
    loadFromFile();

    const char TEACHER_PASSWORD[20] = "teacher123";
    int choice = 0;

    do {
        cout << "\n===== Marks Entry & Grade Calculator =====" << endl;
        cout << "1. Enter / Update Marks (Teacher Only)" << endl;
        cout << "2. View Result of a Student" << endl;
        cout << "3. View Class Result Summary" << endl;
        cout << "4. Save Results to File" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            char enteredPass[20];
            cout << "Enter Teacher Password: ";
            cin >> enteredPass;

            if (strcmp(enteredPass, TEACHER_PASSWORD) == 0) {
                enterOrUpdateMarks();
            } else {
                cout << "Access Denied! Incorrect Password." << endl;
            }
        }
        else if (choice == 2) {
            viewStudentResult();
        }
        else if (choice == 3) {
            viewClassSummary();
        }
        else if (choice == 4) {
            saveToFile();
        }
        else if (choice == 5) {
            cout << "Exiting program. Goodbye!" << endl;
        }
        else {
            cout << "Invalid selection! Try again." << endl;
        }

    } while (choice != 5);

    return 0;
}

// Simplified Grade Calculation (Direct Assignment)
void calculateGrade(Student &s) {
    s.total = s.mid + s.final_exam + s.assignment;
    float percentage = s.total; 

    if (percentage >= 85) {
        s.grade = 'A';
    } else if (percentage >= 70) {
        s.grade = 'B';
    } else if (percentage >= 55) {
        s.grade = 'C';
    } else if (percentage >= 45) {
        s.grade = 'D';
    } else {
        s.grade = 'F';
    }
}

// 1. Enter / Update Marks Function
void enterOrUpdateMarks() {
    char searchRoll[15];
    cin.ignore(); // Clear newline from menu selection
    cout << "Enter Student Roll No to add/update marks: ";
    cin.getline(searchRoll, 15);

    int targetIndex = -1;

    // Check if the student record already exists
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].rollNo, searchRoll) == 0) {
            targetIndex = i;
            cout << "Record found! Updating marks for " << students[i].name << endl;
            break;
        }
    }

    // If it's a completely new student record
    if (targetIndex == -1) {
        if (studentCount >= 100) {
            cout << "Class capacity reached. Cannot add more records!" << endl;
            return;
        }
        targetIndex = studentCount;
        strcpy(students[targetIndex].rollNo, searchRoll);
        
        cout << "New Student Record. Enter Student Name: ";
        cin.getline(students[targetIndex].name, 50);
        studentCount++;
    }

    // Input validation loop for Midterm Marks
    while (true) {
        cout << "Enter Midterm Marks (Max 30): ";
        cin >> students[targetIndex].mid;
        if (students[targetIndex].mid >= 0 && students[targetIndex].mid <= 30) break;
        cout << "Invalid Marks! Please re-enter." << endl;
    }

    // Input validation loop for Final Exam Marks
    while (true) {
        cout << "Enter Final Exam Marks (Max 50): ";
        cin >> students[targetIndex].final_exam;
        if (students[targetIndex].final_exam >= 0 && students[targetIndex].final_exam <= 50) break;
        cout << "Invalid Marks! Please re-enter." << endl;
    }

    // Input validation loop for Assignment Marks
    while (true) {
        cout << "Enter Assignment Marks (Max 20): ";
        cin >> students[targetIndex].assignment;
        if (students[targetIndex].assignment >= 0 && students[targetIndex].assignment <= 20) break;
        cout << "Invalid Marks! Please re-enter." << endl;
    }

    // Calculate total and grade directly
    calculateGrade(students[targetIndex]);
    cout << "Marks successfully updated. Total: " << students[targetIndex].total 
         << " | Grade: " << students[targetIndex].grade << endl;
}

// 2. View Result of a Single Student Function
void viewStudentResult() {
    if (studentCount == 0) {
        cout << "No student entries exist yet." << endl;
        return;
    }

    char searchRoll[15];
    cin.ignore();
    cout << "Enter Roll No to view result: ";
    cin.getline(searchRoll, 15);

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].rollNo, searchRoll) == 0) {
            cout << "\n----------------------------------------" << endl;
            cout << "         STUDENT REPORT CARD            " << endl;
            cout << "----------------------------------------" << endl;
            cout << "Roll No:      " << students[i].rollNo << endl;
            cout << "Name:         " << students[i].name << endl;
            cout << "Midterm:      " << students[i].mid << " / 30" << endl;
            cout << "Final Exam:   " << students[i].final_exam << " / 50" << endl;
            cout << "Assignment:   " << students[i].assignment << " / 20" << endl;
            cout << "----------------------------------------" << endl;
            cout << "Total Marks:  " << students[i].total << " / 100" << endl;
            cout << "Final Grade:  " << students[i].grade << endl;
            cout << "----------------------------------------" << endl;
            return;
        }
    }
    cout << "Student with Roll No '" << searchRoll << "' not found." << endl;
}

// 3. View Class Summary View (Sorted Descending)
void viewClassSummary() {
    if (studentCount == 0) {
        cout << "No student metrics recorded to show." << endl;
        return;
    }

    // Requirements: Sort using Bubble Sort prior to printing data
    bubbleSortDescending();

    cout << "\n--------------------------------------------------------------------------------" << endl;
    cout << "Roll No\t\tName\t\t\tMid(30)\tFinal(50)\tAssig(20)\tTotal\tGrade" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    
    for (int i = 0; i < studentCount; i++) {
        cout << students[i].rollNo << "\t\t"
             << students[i].name << "\t\t"
             << students[i].mid << "\t"
             << students[i].final_exam << "\t\t"
             << students[i].assignment << "\t\t"
             << students[i].total << "\t"
             << students[i].grade << endl;
    }
    cout << "--------------------------------------------------------------------------------" << endl;
}

// Bubble Sort Implementation
void bubbleSortDescending() {
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            // Swap if current total is less than adjacent one (Descending)
            if (students[j].total < students[j+1].total) {
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
}

// 4. File I/O Handling: Save to marks.txt
void saveToFile() {
    ofstream outFile("marks.txt", ios::out);
    if (!outFile) {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        outFile << students[i].rollNo << endl;
        outFile << students[i].name << endl;
        outFile << students[i].mid << endl;
        outFile << students[i].final_exam << endl;
        outFile << students[i].assignment << endl;
        outFile << students[i].total << endl;
        outFile << students[i].grade << endl;
    }
    outFile.close();
    cout << "All current class records securely saved to 'marks.txt'!" << endl;
}

// 5. File I/O Handling: Load on Program Launch
void loadFromFile() {
    ifstream inFile("marks.txt");
    if (!inFile) {
        return; // File doesn't exist yet on first run, skip cleanly
    }

    studentCount = 0;
    while (studentCount < 100 && inFile.getline(students[studentCount].rollNo, 15)) {
        inFile.getline(students[studentCount].name, 50);
        inFile >> students[studentCount].mid;
        inFile >> students[studentCount].final_exam;
        inFile >> students[studentCount].assignment;
        inFile >> students[studentCount].total;
        inFile >> students[studentCount].grade; // Simple char reader
        inFile.ignore(); // Skips trailing newline character to keep stream safe
        studentCount++;
    }
    inFile.close();
}