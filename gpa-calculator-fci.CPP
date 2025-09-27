#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Course {
private:
    string name;
    int credits;
    char gradeLetter;
    double gradeValue;

public:
    Course(string n, int c, char g) : name(n), credits(c), gradeLetter(g) {
        if (gradeLetter == 'A') gradeValue = 4.0;
        else if (gradeLetter == 'B') gradeValue = 3.0;
        else if (gradeLetter == 'C') gradeValue = 2.0;
        else if (gradeLetter == 'D') gradeValue = 1.0;
        else gradeValue = 0.0;
    }

    int getCredits() const { return credits; }
    double getGradeValue() const { return gradeValue; }

    void displayCourse() const {
        cout << name << "\t\t" << credits << "\t\t" << gradeLetter << "\t\t" << gradeValue << endl;
    }
};

class Student {
private:
    string studentName;
    string studentID;
    vector<Course> courses;

public:
    Student(string name, string id) : studentName(name), studentID(id) {}

    void addCourse(const string& name, int credits, char grade) {
        courses.push_back(Course(name, credits, grade));
    }

    double calculateGPA() const {
        double totalQualityPoints = 0.0;
        int totalCredits = 0;

        for (const auto& course : courses) {
            totalQualityPoints += (course.getGradeValue() * course.getCredits());
            totalCredits += course.getCredits();
        }

        if (totalCredits == 0) return 0.0;
        return totalQualityPoints / totalCredits;
    }

    void displayReport() const {
        cout << "\n\n";
        cout << "            GPA CALCULATION REPORT\n";
        cout << "            Faculty of Computers and Information - Tanta University\n";
        cout << "\n";
        cout << "Student Name: " << studentName << "\n";
        cout << "Student ID:   " << studentID << "\n";
        cout << "\n";

        if (courses.empty()) {
            cout << "No courses added yet.\n";
            return;
        }

        cout << "Course Name\tCredits\t\tGrade Letter\tGrade Value" << endl;
        cout << "\n";

        for (const auto& course : courses) {
            course.displayCourse();
        }

        cout << "\n";

        double finalGPA = calculateGPA();
        cout << "Total GPA: " << finalGPA << "\n";
        cout << "\n";
    }
};

void getCourseDetails(Student& student) {
    string name;
    int credits;
    char grade;
    int numCourses;

    cout << "\nHow many courses will you enter? ";
    
    while (!(cin >> numCourses) || numCourses <= 0) {
        cout << "Invalid input. Please enter a positive number of courses: ";
        cin.clear();
        cin.ignore(10000, '\n'); 
    }

    for (int i = 0; i < numCourses; ++i) {
        cout << "\n  Enter details for Course " << i + 1 << "\n";
        cin.ignore(10000, '\n'); 

        cout << "Course Name (e.g., Programming, Math): ";
        getline(cin, name);

        cout << "Course Credits (e.g., 3, 4): ";
        while (!(cin >> credits) || credits <= 0) {
            cout << "Invalid input. Please enter positive credits: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Final Grade Letter (A, B, C, D, F): ";
        cin >> grade;

        student.addCourse(name, credits, grade);
    }
}

void runCalculator() {
    string name, id;
    
    cin.clear(); 
    cin.sync();

    cout << "Enter Student Name: ";
    getline(cin, name);

    cout << "Enter Student ID: ";
    getline(cin, id);

    Student student(name, id);

    getCourseDetails(student);

    student.displayReport();
}


int main() {
    char repeat;

    cout << "  *** GPA Calculator for FCI - Tanta University ***\n";
    cout << "\n";

    do {
        runCalculator();

        cout << "\nDo you want to calculate another GPA? (Y/N): ";
        cin >> repeat;
        
        cin.ignore(10000, '\n');
        
    } while (repeat == 'Y' || repeat == 'y');

    cout << "\nProgram finished. Goodbye!\n";

    return 0;
}