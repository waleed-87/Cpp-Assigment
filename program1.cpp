#include <iostream>
#include <fstream>  // Required for file handling
#include <cstring>  // Required for strcmp()

using namespace std;

// Entity Structure
struct Student {
    char name[50];
    char rollNo[15];
    char program[30];
    int semester;
};

// Global variables to hold data
Student students[100];
int studentCount = 0; // Tracks how many students are currently loaded

// Function Prototypes
void addStudent();
void viewAllStudents();
void searchStudent();
void saveToFile();
void loadFromFile();

int main() {
    // Load existing records right when the program starts
    loadFromFile();

    const int TEACHER_PASS = 123;
    int opt = 0;

    // Use a do-while loop for the menu as required
    do {
        cout << "\n===== Student Registration System =====" << endl;
        cout << "1. Add New Student" << endl;
        cout << "2. View All Students" << endl;
        cout << "3. Search by Roll No" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        cin >> opt;

        if (opt == 1) {
            int input_pass = 0;
            cout << "Enter Teacher Portal Password: ";
            cin >> input_pass;
            
            if (input_pass == TEACHER_PASS) {
                addStudent();
            } else {
                cout << "Incorrect Password! Access Denied." << endl;
            }
        }
        else if (opt == 2) {
            viewAllStudents();
        }
        else if (opt == 3) {
            searchStudent();
        }
        else if (opt == 4) {
            cout << "Exiting program. Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice! Please try again." << endl;
        }

    } while (opt != 4);

    return 0;
}

// 1. Add New Student Function
void addStudent() {
    if (studentCount >= 100) {
        cout << "Database full! Cannot add more students." << endl;
        return;
    }

    Student s;
    cin.ignore(); // Clear the input buffer newline

    cout << "Enter a Student Name: ";
    cin.getline(s.name, 50); // Correct way to read strings into char arrays

    cout << "Enter a Roll No: ";
    cin.getline(s.rollNo, 15);

    cout << "Enter a Program: ";
    cin.getline(s.program, 30);

    // Validate semester input (must be 1-8)
    while (true) {
        cout << "Enter a Sem (1-8): ";
        cin >> s.semester;
        
        if (s.semester >= 1 && s.semester <= 8) {
            break; // Valid input, break validation loop
        } else {
            cout << "Invalid semester! Must be between 1 and 8." << endl;
        }
    }

    // Add to our runtime array and save to file
    students[studentCount] = s;
    studentCount++;
    
    saveToFile(); 
    cout << "Student successfully added and saved to file!" << endl;
}

// 2. View All Students Function (Formatted Table)
void viewAllStudents() {
    if (studentCount == 0) {
        cout << "\nNo records found." << endl;
        return;
    }

    cout << "\n----------------------------------------------------------------------" << endl;
    cout << "Roll No\t\tName\t\t\tProgram\t\tSemester" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    
    // For loop used to iterate through records
    for (int i = 0; i < studentCount; i++) {
        cout << students[i].rollNo << "\t\t" 
             << students[i].name << "\t\t" 
             << students[i].program << "\t\t" 
             << students[i].semester << endl;
    }
    cout << "----------------------------------------------------------------------" << endl;
}

// 3. Search Student by Roll No Function
void searchStudent() {
    if (studentCount == 0) {
        cout << "No records available to search." << endl;
        return;
    }

    char searchRoll[15];
    cin.ignore();
    cout << "Enter Roll No to search: ";
    cin.getline(searchRoll, 15);

    bool found = false;
    for (int i = 0; i < studentCount; i++) {
        // Using strcmp() to compare roll numbers as required
        if (strcmp(students[i].rollNo, searchRoll) == 0) {
            cout << "\nStudent Found!" << endl;
            cout << "Name: " << students[i].name << endl;
            cout << "Roll No: " << students[i].rollNo << endl;
            cout << "Program: " << students[i].program << endl;
            cout << "Semester: " << students[i].semester << endl;
            found = true;
            break; 
        }
    }

    if (!found) {
        cout << "Student with Roll No '" << searchRoll << "' not found." << endl;
    }
}

// 4. File Handling: Save to File
void saveToFile() {
    ofstream outFile("students.txt", ios::out); // Rewrites file cleanly with updated data
    if (!outFile) {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        outFile << students[i].name << endl;
        outFile << students[i].rollNo << endl;
        outFile << students[i].program << endl;
        outFile << students[i].semester << endl;
    }
    outFile.close();
}

// 5. File Handling: Load on Startup
void loadFromFile() {
    ifstream inFile("students.txt");
    if (!inFile) {
        // If file doesn't exist yet, that's fine (first run experience)
        return;
    }

    studentCount = 0;
    while (studentCount < 100 && inFile.getline(students[studentCount].name, 50)) {
        inFile.getline(students[studentCount].rollNo, 15);
        inFile.getline(students[studentCount].program, 30);
        inFile >> students[studentCount].semester;
        inFile.ignore(); // Skips the trailing newline character after reading the integer
        studentCount++;
    }
    inFile.close();
}