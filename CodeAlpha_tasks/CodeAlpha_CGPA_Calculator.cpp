#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

struct Course {
    int id;
    float creditHours;
    float gradePoint;
};

int main() {
    int n;
    float semTotalCredits = 0.0;
    float semTotalPoints = 0.0;

    cout << "=== GPA & CGPA Calculator ===" << endl;
    cout << "Enter the number of courses for this semester: ";
    cin >> n;

    vector<Course> courses(n);

    // Input Phase
    for (int i = 0; i < n; ++i) {
        courses[i].id = i + 1;
        cout << "\n--- Course " << (i + 1) << " ---" << endl;
        cout << "Enter Credit Hours : ";
        cin >> courses[i].creditHours;
        cout << "Enter Grade Point : ";
        cin >> courses[i].gradePoint;

        semTotalCredits += courses[i].creditHours;
        semTotalPoints += (courses[i].gradePoint * courses[i].creditHours);
    }

    // Calculation Phase - Semester GPA
    float semesterGPA = 0.0;
    if (semTotalCredits > 0) {
        semesterGPA = semTotalPoints / semTotalCredits;
    }

    // CGPA Phase - Check for previous semesters
    float previousCGPA = 0.0;
    float previousCredits = 0.0;
    char hasPrevious;
    
    cout << "\nDo you have results from previous semesters? (y/n): ";
    cin >> hasPrevious;

    if (hasPrevious == 'y' || hasPrevious == 'Y') {
        cout << "Enter Previous CGPA: ";
        cin >> previousCGPA;
        cout << "Enter Total Credits from Previous Semesters: ";
        cin >> previousCredits;
    }

    float totalOverallCredits = semTotalCredits + previousCredits;
    float totalOverallPoints = semTotalPoints + (previousCGPA * previousCredits);
    float finalCGPA = (totalOverallCredits > 0) ? (totalOverallPoints / totalOverallCredits) : 0.0;

    // Output Phase
    cout << "\n==========================================" << endl;
    cout << "           COURSE SUMMARY                 " << endl;
    cout << "==========================================" << endl;
    cout << left << setw(10) << "Course" << setw(15) << "Credits" << setw(10) << "Grade" << endl;
    cout << "------------------------------------------" << endl;
    
    for (const auto& c : courses) {
        cout << left << setw(10) << c.id 
             << setw(15) << c.creditHours 
             << setw(10) << c.gradePoint << endl;
    }
    cout << "------------------------------------------" << endl;

    cout << fixed << setprecision(2);
    cout << "Semester Total Credits: " << semTotalCredits << endl;
    cout << "Semester GPA:           " << semesterGPA << endl;
    
    if (hasPrevious == 'y' || hasPrevious == 'Y') {
        cout << "------------------------------------------" << endl;
        cout << "Overall CGPA:           " << finalCGPA << endl;
    } else {
        cout << "Overall CGPA:           " << semesterGPA << endl;
    }
    cout << "==========================================" << endl;

    return 0;
}