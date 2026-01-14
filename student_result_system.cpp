#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <cctype>

using namespace std;
const int SUBJECTS=5; //No.of Subjects


class Student {
private:
    string studentID;
    string studentName;
    int marks[SUBJECTS];  
    int totalMarks;
    double percentage;
    string grade;
    double cgpa;
    bool passed; 

public:
    // Constructor
    Student() : totalMarks(0), percentage(0.0), grade(""), cgpa(0.0), passed(false) {
        for (int i = 0; i < 5; i++) {
            marks[i] = 0;
        }
    }

    // Parameterized constructor
    Student(const string& id, const string& n, const int m[5]) : studentID(id), studentName(n), 
            totalMarks(0), percentage(0.0), grade(""), cgpa(0.0), passed(false) {
        for (int i = 0; i < 5; i++) {
            marks[i] = m[i];
        }
    }

    // Getters
    string getStudentID() const { return studentID; }
    string getName() const { return studentName; }
    int getMark(int index) const { return marks[index]; }
    int getTotalMarks() const { return totalMarks; }
    double getPercentage() const { return percentage; }
    string getGrade() const { return grade; }
    double getCGPA() const { return cgpa; }
    bool isPassed() const { return passed; }

    // Setters
    void setStudentID(const string& id) { studentID = id; }
    void setName(const string& n) { studentName = n; }
    void setMarks(const int m[5]) {
        for (int i = 0; i < 5; i++) {
            marks[i] = m[i];
        }
    }
    void setMark(int index, int mark) { marks[index] = mark; }

    // Validation methods 
    static bool isValidID(const string& id);
    static bool isValidName(const string& studentName);
    static bool isValidMarks(int mark);

    // Calculation methods
    void calculateResults();
    static string assignGrade(double percentage);
    static double calculateCGPA(const string& grade);

    // Display student information
    void display() const;
};

// StudentResultSystem class to manage student operations
class StudentResultSystem {
private:
    vector<Student> students;
    vector<string> studentIDs;  

    bool isDuplicateID(const string& id) const;
    void parseStudentFromLine(const string& line, int lineNumber);

public:
    // Constructor
    StudentResultSystem() {}

    // File operations
    void readStudentDataFromFile(const string& filename);
    void writeResultsToFile(const string& filename) const;

    // Operations
    void processAllStudents();
    void displayResults() const;
    void displayStatistics() const;

    // Getters
    int getStudentCount() const { return students.size(); }
    bool isEmpty() const { return students.empty(); }
};



// Validate Student ID (must be unique and alphanumeric).
bool Student::isValidID(const string& id) {
    if (id.empty()) return false;
    for (char c : id) {
        if (!isalnum(c)) {
            return false;
        }
    }
    return true;
}

// Validate Name (only alphabets, no digits or special characters).
bool Student::isValidName(const string& studentName) {
    if (studentName.empty()) return false;
    for (char c : studentName) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

// Validate Marks (should be in range [0, 100])
bool Student::isValidMarks(int mark) {
    return (mark >= 0 && mark <= 100);
}

// Calculate student results 
void Student::calculateResults() {
   
    totalMarks = 0;
    for (int i = 0; i < 5; i++) {
        totalMarks += marks[i];
    }
    
  
    percentage = (totalMarks / 500.0) * 100.0;
    

    passed = true;
    for (int i = 0; i < 5; i++) {
        if (marks[i] < 50) {
            passed = false;
            break;
        }
    }
    

    grade = assignGrade(percentage);
    

    cgpa = calculateCGPA(grade);
}

// Assign grade based on percentage
// ≥ 90 → O
// 85–90 → A+
// 75–85 → A
// 65–75 → B+
// 60–65 → B
// 55-60 → C
// 50–55 → D
// < 50 → F
string Student::assignGrade(double percentage) {
    if (percentage >= 90) return "O";
    else if (percentage >= 85) return "A+";
    else if (percentage >= 75) return "A";
    else if (percentage >= 65) return "B+";
    else if (percentage >= 60) return "B";
    else if (percentage >= 55) return "C";
    else if (percentage >= 50) return "D";
    else return "F";
}


double Student::calculateCGPA(const string& grade) {
    if (grade == "O") return 10.0;
    else if (grade == "A+") return 9.0;
    else if (grade == "A") return 8.0;
    else if (grade == "B+") return 7.5;
    else if (grade == "B") return 7.0;
    else if (grade == "C") return 6.0;
    else if (grade == "D") return 5.0;
    else if (grade == "F") return 0.0;
    else return 0.0;
}

// Display student information
void Student::display() const {
    cout << left << setw(15) << studentID 
         << setw(25) << studentName 
         << setw(8) << marks[0] 
         << setw(8) << marks[1] 
         << setw(8) << marks[2] 
         << setw(8) << marks[3] 
         << setw(8) << marks[4] 
         << setw(10) << totalMarks 
         << setw(12) << fixed << setprecision(2) << percentage 
         << setw(8) << grade 
         << setw(8) << fixed << setprecision(2) << cgpa 
         << endl;
}



// Check for duplicate IDs
bool StudentResultSystem::isDuplicateID(const string& id) const {
    for (const string& existingID : studentIDs) {
        if (existingID == id) {
            return true;
        }
    }
    return false;
}

// Parse student data from a line
void StudentResultSystem::parseStudentFromLine(const string& line, int lineNumber) {
    Student student;
    vector<string> tokens;
    istringstream iss(line);
    string token;
    
    // Read all tokens
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    // Need at least 5 tokens: ID + NAME + 5 marks 
    if (tokens.size() < 5) {
        cerr << "Warning: Line " << lineNumber << " - Insufficient data" << endl;
        return;
    }
    
    // First token is Student ID
    student.setStudentID(tokens[0]);
    
    // Validate ID
    if (!Student::isValidID(student.getStudentID())) {
        cerr << "Warning: Line " << lineNumber << " - Invalid Student ID: " << student.getStudentID() 
             << " (must be alphanumeric)" << endl;
        return;
    }
    
    // Check for duplicates
    if (isDuplicateID(student.getStudentID())) {
        cerr << "Warning: Line " << lineNumber << " - Duplicate Student ID: " << student.getStudentID() << endl;
        return;
    }
    
    // Last 5 tokens should be marks, everything in between is the name
    vector<int> markValues;
    int markStartIdx = tokens.size() - 5;
    bool validMarks = true;
    
    for (int i = markStartIdx; i < tokens.size(); i++) {
        try {
            int mark = stoi(tokens[i]);
            if (!Student::isValidMarks(mark)) {
                cerr << "Warning: Line " << lineNumber << " - Invalid marks: " << mark 
                     << " (must be in range [0, 100])" << endl;
                validMarks = false;
                break;
            }
            markValues.push_back(mark);
        } catch (...) {
            validMarks = false;
            cerr << "Warning: Line " << lineNumber << " - Invalid marks format" << endl;
            break;
        }
    }
    
    if (!validMarks || markValues.size() != 5) {
        return;
    }
    
    //set marks
    int marksArray[5];
    for (int i = 0; i < 5; i++) {
        marksArray[i] = markValues[i];
    }
    student.setMarks(marksArray);
    
    //Extract name
    string name = "";
    for (int i = 1; i < markStartIdx; i++) {
        if (i > 1) name += " ";
        // Remove quotes if present
        string namePart = tokens[i];
        if (namePart.front() == '"') namePart = namePart.substr(1);
        if (namePart.back() == '"') namePart = namePart.substr(0, namePart.length() - 1);
        name += namePart;
    }
    student.setName(name);
    
    // Validate Name
    if (!Student::isValidName(student.getName())) {
        cerr << "Warning: Line " << lineNumber << " - Invalid Name: " << student.getName() 
             << " (must contain only alphabets and spaces)" << endl;
        return;
    }
    
    // Add student to the system
    studentIDs.push_back(student.getStudentID());
    students.push_back(student);
}

/*Read student data from file
 Expected format per line: StudentID Name Mark1 Mark2 Mark3 Mark4 Mark5 
or StudentID "Full Name with spaces" Mark1 Mark2 Mark3 Mark4 Mark5*/
void StudentResultSystem::readStudentDataFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return;
    }
    
    string line;
    int lineNumber = 0;
    
    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        parseStudentFromLine(line, lineNumber);
    }
    
    file.close();
    cout << "Successfully read " << students.size() << " student record(s) from file." << endl;
}

// calculate results for all students
void StudentResultSystem::processAllStudents() {
    for (Student& student : students) {
        student.calculateResults();
    }
}

// Display results in tabular format
void StudentResultSystem::displayResults() const {

    cout << "STUDENT RESULTS REPORT" << endl;
  
    cout << string(150, '*') << endl;
    cout << left << setw(15) << "Student ID" 
         << setw(25) << "Name" 
         << setw(8) << "Sub1" 
         << setw(8) << "Sub2" 
         << setw(8) << "Sub3" 
         << setw(8) << "Sub4" 
         << setw(8) << "Sub5" 
         << setw(10) << "Total" 
         << setw(12) << "Percentage" 
         << setw(8) << "Grade" 
         << setw(8) << "CGPA" 
         << endl;
    
    cout << string(150, '*') << endl;
    
    for (const Student& student : students) {
        student.display();
    }
    
    cout << string(150, '*') << endl;
}


void StudentResultSystem::displayStatistics() const {
    if (students.empty()) return;
    
    double sumPercentage = 0;
    double maxPercentage = students[0].getPercentage();
    double minPercentage = students[0].getPercentage();
    
    // Count students in each grade category
    int gradeCountO = 0, gradeCountAPlus = 0, gradeCountA = 0;
    int gradeCountBPlus = 0, gradeCountB = 0, gradeCountC = 0;
    int gradeCountD = 0, gradeCountF = 0;
    
    for (const Student& student : students) {
        double percentage = student.getPercentage();
        sumPercentage += percentage;
        if (percentage > maxPercentage) maxPercentage = percentage;
        if (percentage < minPercentage) minPercentage = percentage;
        
        string grade = student.getGrade();
        if (grade == "O") gradeCountO++;
        else if (grade == "A+") gradeCountAPlus++;
        else if (grade == "A") gradeCountA++;
        else if (grade == "B+") gradeCountBPlus++;
        else if (grade == "B") gradeCountB++;
        else if (grade == "C") gradeCountC++;
        else if (grade == "D") gradeCountD++;
        else if (grade == "F") gradeCountF++;
    }
    
    double classAverage = sumPercentage / students.size();
    
    
    cout << "STATISTICS" << endl;
    cout << string(150, '*') << endl;
    cout << "Class Average Percentage: " << fixed << setprecision(2) << classAverage << "%" << endl;
    cout << "Highest Percentage: " << fixed << setprecision(2) << maxPercentage << "%" << endl;
    cout << "Lowest Percentage: " << fixed << setprecision(2) << minPercentage << "%" << endl;
    cout << "\nGrade Distribution:" << endl;
    cout << "  Grade O:  " << gradeCountO << " student(s)" << endl;
    cout << "  Grade A+: " << gradeCountAPlus << " student(s)" << endl;
    cout << "  Grade A:  " << gradeCountA << " student(s)" << endl;
    cout << "  Grade B+: " << gradeCountBPlus << " student(s)" << endl;
    cout << "  Grade B:  " << gradeCountB << " student(s)" << endl;
    cout << "  Grade C:  " << gradeCountC << " student(s)" << endl;
    cout << "  Grade D:  " << gradeCountD << " student(s)" << endl;
    cout << "  Grade F:  " << gradeCountF << " student(s)" << endl;
    cout << string(150, '*') << endl;
}

// Write results to output file
void StudentResultSystem::writeResultsToFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot create output file " << filename << endl;
        return;
    }
    
 
    file << "STUDENT RESULTS REPORT" << endl;
    file << string(150, '*') << endl;
    
    file << left << setw(15) << "Student ID" 
         << setw(25) << "Name" 
         << setw(8) << "Sub1" 
         << setw(8) << "Sub2" 
         << setw(8) << "Sub3" 
         << setw(8) << "Sub4" 
         << setw(8) << "Sub5" 
         << setw(10) << "Total" 
         << setw(12) << "Percentage" 
         << setw(8) << "Grade" 
         << setw(8) << "CGPA" 
         << endl;
    
    file << string(150, '*') << endl;
    
    for (const Student& student : students) {
        file << left << setw(15) << student.getStudentID() 
             << setw(25) << student.getName() 
             << setw(8) << student.getMark(0) 
             << setw(8) << student.getMark(1) 
             << setw(8) << student.getMark(2) 
             << setw(8) << student.getMark(3) 
             << setw(8) << student.getMark(4) 
             << setw(10) << student.getTotalMarks() 
             << setw(12) << fixed << setprecision(2) << student.getPercentage() 
             << setw(8) << student.getGrade() 
             << setw(8) << fixed << setprecision(2) << student.getCGPA() 
             << endl;
    }
    
    file << string(150, '*') << endl;
    
    // Write statistics
    double sumPercentage = 0;
    double maxPercentage = students[0].getPercentage();
    double minPercentage = students[0].getPercentage();
    int gradeCountO = 0, gradeCountAPlus = 0, gradeCountA = 0;
    int gradeCountBPlus = 0, gradeCountB = 0, gradeCountC = 0;
    int gradeCountD = 0, gradeCountF = 0;
    
    for (const Student& student : students) {
        double percentage = student.getPercentage();
        sumPercentage += percentage;
        if (percentage > maxPercentage) maxPercentage = percentage;
        if (percentage < minPercentage) minPercentage = percentage;
        
        string grade = student.getGrade();
        if (grade == "O") gradeCountO++;
        else if (grade == "A+") gradeCountAPlus++;
        else if (grade == "A") gradeCountA++;
        else if (grade == "B+") gradeCountBPlus++;
        else if (grade == "B") gradeCountB++;
        else if (grade == "C") gradeCountC++;
        else if (grade == "D") gradeCountD++;
        else if (grade == "F") gradeCountF++;
    }
    
    double classAverage = sumPercentage / students.size();
    
    file << "\n" << string(150, '*') << endl;
    file << "STATISTICS" << endl;
    file << string(150, '*') << endl;
    file << "Class Average Percentage: " << fixed << setprecision(2) << classAverage << "%" << endl;
    file << "Highest Percentage: " << fixed << setprecision(2) << maxPercentage << "%" << endl;
    file << "Lowest Percentage: " << fixed << setprecision(2) << minPercentage << "%" << endl;
    file << "\nGrade Distribution:" << endl;
    file << "  Grade O:  " << gradeCountO << " student(s)" << endl;
    file << "  Grade A+: " << gradeCountAPlus << " student(s)" << endl;
    file << "  Grade A:  " << gradeCountA << " student(s)" << endl;
    file << "  Grade B+: " << gradeCountBPlus << " student(s)" << endl;
    file << "  Grade B:  " << gradeCountB << " student(s)" << endl;
    file << "  Grade C:  " << gradeCountC << " student(s)" << endl;
    file << "  Grade D:  " << gradeCountD << " student(s)" << endl;
    file << "  Grade F:  " << gradeCountF << " student(s)" << endl;
    file << string(150, '*') << endl;
    
    file.close();
}


int main() {
    string inputFilename = "student_data.txt";
    string outputFilename = "student_results.txt";
    
    cout << "Student Result Processing System" << endl;
    cout << "Reading student data from file: " << inputFilename << endl;
    
    
    StudentResultSystem system;
    

    system.readStudentDataFromFile(inputFilename);
    
    if (system.isEmpty()) {
        cout << "Error: No valid student data found in file!" << endl;
        return 1;
    }
    
 
    system.processAllStudents();
    

    system.displayResults();
    

    system.displayStatistics();
 
    system.writeResultsToFile(outputFilename);
    cout << "\nResults have been saved to: " << outputFilename << endl;
    
    return 0;
}
