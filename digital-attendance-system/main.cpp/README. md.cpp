/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

/* ================= STUDENT CLASS ================= */

class Student {
public:
    string index;
    string name;

    Student() {}
    Student(string i, string n) {
        index = i;
        name = n;
    }
};

vector<Student> students;

/* ================= ATTENDANCE RECORD ================= */

class AttendanceRecord {
public:
    string index;
    string status; // P / A / L
};

/* ================= SESSION CLASS ================= */

class AttendanceSession {
public:
    string filename;
    vector<AttendanceRecord> records;
};

/* ================= STUDENT FUNCTIONS ================= */

void loadStudents() {
    students.clear();
    ifstream file("students.txt");
    string index, name;

    while (getline(file, index, ',')) {
        getline(file, name);
        students.push_back(Student(index, name));
    }

    file.close();
}

void saveStudents() {
    ofstream file("students.txt");

    for (Student s : students) {
        file << s.index << "," << s.name << endl;
    }

    file.close();
}

void addStudent() {
    string index, name;

    cout << "Enter index number: ";
    cin >> index;
    cin.ignore();

    cout << "Enter name: ";
    getline(cin, name);

    students.push_back(Student(index, name));
    saveStudents();

    cout << "Student added successfully.\n";
}

void viewStudents() {
    cout << "\nRegistered Students:\n";

    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }

    for (Student s : students) {
        cout << s.index << " - " << s.name << endl;
    }
}

void searchStudent() {
    string id;
    cout << "Enter index to search: ";
    cin >> id;

    for (Student s : students) {
        if (s.index == id) {
            cout << "Found: " << s.name << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

/* ================= SESSION FUNCTIONS ================= */

string createSession() {
    string course, date;
    cout << "Course code: ";
    cin >> course;
    cout << "Date (YYYY_MM_DD): ";
    cin >> date;

    string filename = "session_" + course + "_" + date + ".txt";
    ofstream file(filename);

    for (Student s : students) {
        file << s.index << ",A\n"; // default Absent
    }

    file.close();

    cout << "Session created: " << filename << endl;
    return filename;
}

vector<AttendanceRecord> loadSession(string filename) {
    vector<AttendanceRecord> records;
    ifstream file(filename);
    string index, status;

    while (getline(file, index, ',')) {
        getline(file, status);
        records.push_back({index, status});
    }

    file.close();
    return records;
}

void saveSession(string filename, vector<AttendanceRecord> records) {
    ofstream file(filename);

    for (auto r : records) {
        file << r.index << "," << r.status << endl;
    }

    file.close();
}

void markAttendance() {
    string filename;
    cout << "Enter session filename: ";
    cin >> filename;

    vector<AttendanceRecord> records = loadSession(filename);

    if (records.empty()) {
        cout << "Session not found or empty.\n";
        return;
    }

    cout << "Mark attendance (P=Present A=Absent L=Late)\n";

    for (auto &r : records) {
        cout << r.index << ": ";
        cin >> r.status;
    }

    saveSession(filename, records);
    cout << "Attendance updated.\n";
}

/* ================= REPORT FUNCTIONS ================= */

void displaySession(string filename) {
    vector<AttendanceRecord> records = loadSession(filename);

    cout << "\nAttendance List:\n";
    for (auto r : records) {
        cout << r.index << " - " << r.status << endl;
    }
}

void summaryReport() {
    string filename;
    cout << "Enter session filename: ";
    cin >> filename;

    vector<AttendanceRecord> records = loadSession(filename);

    int p = 0, a = 0, l = 0;

    for (auto r : records) {
        if (r.status == "P") p++;
        else if (r.status == "A") a++;
        else if (r.status == "L") l++;
    }

    cout << "\nSummary Report:\n";
    cout << "Present: " << p << endl;
    cout << "Absent: " << a << endl;
    cout << "Late: " << l << endl;
}

/* ================= MAIN MENU ================= */

void menu() {
    cout << "\n===== DIGITAL ATTENDANCE SYSTEM =====\n";
    cout << "1. Add student\n";
    cout << "2. View students\n";
    cout << "3. Search student\n";
    cout << "4. Create session\n";
    cout << "5. Mark attendance\n";
    cout << "6. Display session\n";
    cout << "7. Summary report\n";
    cout << "8. Exit\n";
    cout << "Choice: ";
}

int main() {
    loadStudents();

    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: viewStudents(); break;
        case 3: searchStudent(); break;
        case 4: createSession(); break;
        case 5: markAttendance(); break;
        case 6: {
            string file;
            cout << "Enter session filename: ";
            cin >> file;
            displaySession(file);
            break;
        }
        case 7: summaryReport(); break;
        }

    } while (choice != 8);

    cout << "Goodbye.\n";
    return 0;
}