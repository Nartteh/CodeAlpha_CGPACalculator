/*
 * 
 *  CGPA Calculator
 *  Author : Nartteh
 *  Intern ID : CA/DF1/56079
 *  Organisation : CodeAlpha
 *  Task   : Task 1 — CGPA Calculator
 * 
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// ── Data structures ──────────────────────────────────────────

struct Course {
    string name;
    double creditHours;
    double gradePoints;      // 0.0 – 4.0
};

struct Semester {
    int    number;
    vector<Course> courses;
    double semesterGPA;      // computed after input
};

// ── Helper: safe numeric input ────────────────────────────────

double getDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

int getInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Enter a whole number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// ── Display separator ─────────────────────────────────────────

void separator(char ch = '-', int width = 55) {
    cout << string(width, ch) << "\n";
}

// ── Compute GPA from a list of courses ───────────────────────

double computeGPA(const vector<Course>& courses) {
    double totalWeighted = 0.0;
    double totalCredits  = 0.0;
    for (const auto& c : courses) {
        totalWeighted += c.gradePoints * c.creditHours;
        totalCredits  += c.creditHours;
    }
    return (totalCredits == 0.0) ? 0.0 : (totalWeighted / totalCredits);
}

// ── Input one semester ────────────────────────────────────────

Semester inputSemester(int semNum) {
    Semester sem;
    sem.number = semNum;

    cout << "\n";
    separator('=');
    cout << "  SEMESTER " << semNum << "\n";
    separator('=');

    int numCourses = getInt("  How many courses this semester? (1-20): ", 1, 20);

    for (int i = 1; i <= numCourses; i++) {
        Course c;
        cout << "\n  Course " << i << ":\n";

        cout << "    Name        : ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear any leftover
        // Use getline so names with spaces work
        // (The ignore above handles leftover newline from getInt)
        getline(cin, c.name);
        if (c.name.empty()) c.name = "Course " + to_string(i);

        c.creditHours = getDouble("    Credit Hours : ", 0.5, 6.0);
        c.gradePoints = getDouble("    Grade Points (0.0 - 4.0): ", 0.0, 4.0);

        sem.courses.push_back(c);
    }

    sem.semesterGPA = computeGPA(sem.courses);
    return sem;
}

// ── Display one semester summary ──────────────────────────────

void displaySemester(const Semester& sem) {
    cout << "\n";
    separator();
    cout << "  Semester " << sem.number << " Results\n";
    separator();
    cout << left
         << setw(22) << "  Course"
         << setw(10) << "Credits"
         << setw(10) << "Points"
         << "Weighted\n";
    separator();

    for (const auto& c : sem.courses) {
        cout << fixed << setprecision(1)
             << "  " << left << setw(20) << c.name
             << setw(10) << c.creditHours
             << setw(10) << c.gradePoints
             << (c.gradePoints * c.creditHours) << "\n";
    }

    separator();
    cout << fixed << setprecision(2)
         << "  Semester GPA : " << sem.semesterGPA << "\n";
    separator();
}

// ── Grade classification ──────────────────────────────────────

string classify(double cgpa) {
    if (cgpa >= 3.6) return "First Class (Distinction)";
    if (cgpa >= 3.0) return "Second Class Upper";
    if (cgpa >= 2.5) return "Second Class Lower";
    if (cgpa >= 2.0) return "Pass";
    return "Fail — Below minimum standing";
}

// ── Main ──────────────────────────────────────────────────────

int main() {
    cout << "\n";
    separator('*');
    cout << "  CodeAlpha Internship Task 1\n";
    cout << "  CGPA CALCULATOR\n";
    separator('*');

    int numSemesters = getInt("\nHow many semesters do you want to enter? (1-12): ", 1, 12);

    vector<Semester> semesters;

    for (int s = 1; s <= numSemesters; s++) {
        // Re-prompt name inside inputSemester; need fresh cin state
        // Flush before entering semester input
        Semester sem;
        sem.number = s;

        cout << "\n";
        separator('=');
        cout << "  SEMESTER " << s << "\n";
        separator('=');

        int numCourses = getInt("  How many courses this semester? (1-20): ", 1, 20);

        for (int i = 1; i <= numCourses; i++) {
            Course c;
            cout << "\n  Course " << i << ":\n";
            cout << "    Name (no spaces needed): ";
            cin >> c.name;

            c.creditHours = getDouble("    Credit Hours        : ", 0.5, 6.0);
            c.gradePoints = getDouble("    Grade Points (0-4.0): ", 0.0, 4.0);

            sem.courses.push_back(c);
        }

        sem.semesterGPA = computeGPA(sem.courses);
        semesters.push_back(sem);
    }

    // ── Per-semester display ──────────────────────────────────
    cout << "\n\n";
    separator('*');
    cout << "  RESULTS SUMMARY\n";
    separator('*');

    for (const auto& sem : semesters) {
        displaySemester(sem);
    }

    // ── Overall CGPA ─────────────────────────────────────────
    vector<Course> allCourses;
    for (const auto& sem : semesters) {
        for (const auto& c : sem.courses) {
            allCourses.push_back(c);
        }
    }

    double cgpa = computeGPA(allCourses);

    cout << "\n";
    separator('*');
    cout << fixed << setprecision(2);
    cout << "  Overall CGPA   : " << cgpa << " / 4.00\n";
    cout << "  Classification : " << classify(cgpa) << "\n";
    separator('*');
    cout << "\n";

    return 0;
}
