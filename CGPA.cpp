// CODEALPHA TASK -1


// CGPA CALCULATOR 


#include <bits/stdc++.h>
using namespace std;

// Map common letter grades to grade points (modify to match your college scale)
double letterToPoint(const string &g) {
    string grade = g;
    for (auto &c : grade) c = toupper(c);
    if (grade == "A+" || grade == "O") return 10.0;
    if (grade == "A-") return 9.0;
    if (grade == "B+") return 8.0;
    if (grade == "B") return 7.0;
    if (grade == "B-") return 6.0;
    if (grade == "C+") return 5.0;
    if (grade == "C") return 4.0;
    if (grade == "D") return 3.0;
    if (grade == "F" || grade == "E") return 0.0;
    return -1.0; // indicates not a letter grade
}

double readGradePoint(const string &input) {
    // Try interpret as letter grade, else as numeric grade-point
    double g = letterToPoint(input);
    if (g >= 0) return g;
    // else parse numeric
    try {
        double val = stod(input);
        if (val < 0 || val > 10) {
            cout << "Warning: numeric grade point outside 0-10 range. Using as given.\n";
        }
        return val;
    } catch (...) {
        cout << "Invalid grade input '" << input << "'. Assuming 0.\n";
        return 0.0;
    }
}

int main() {
    cout << "=== CGPA Calculator ===\n";
    int semesters;
    cout << "Enter number of semesters: ";
    while (!(cin >> semesters) || semesters <= 0) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a positive integer: ";
    }

    double totalQualityPointsAll = 0.0;
    double totalCreditsAll = 0.0;

    for (int sem = 1; sem <= semesters; ++sem) {
        cout << "\n-- Semester " << sem << " --\n";
        int courses;
        cout << "Enter number of courses in semester " << sem << ": ";
        while (!(cin >> courses) || courses <= 0) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a positive integer for courses: ";
        }
        double semQuality = 0.0;
        double semCredits = 0.0;

        for (int i = 1; i <= courses; ++i) {
            cout << "Course " << i << " - Enter grade (letter like A, A- or numeric grade point): ";
            string gradeInput;
            cin >> gradeInput;
            double gp = readGradePoint(gradeInput);

            cout << "Course " << i << " - Enter credit hours: ";
            double credits;
            while (!(cin >> credits) || credits <= 0) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a positive number for credits: ";
            }

            double quality = gp * credits;
            semQuality += quality;
            semCredits += credits;

            cout << "  Recorded: grade-point=" << gp << ", credits=" << credits
                 << ", qualityPoints=" << quality << "\n";
        }

        double semGPA = (semCredits > 0) ? (semQuality / semCredits) : 0.0;
        cout << fixed << setprecision(3);
        cout << "Semester " << sem << " GPA: " << semGPA << "  (Total credits: " << semCredits << ")\n";

        totalQualityPointsAll += semQuality;
        totalCreditsAll += semCredits;
    }

    double cgpa = (totalCreditsAll > 0) ? (totalQualityPointsAll / totalCreditsAll) : 0.0;
    cout << "\nOverall CGPA: " << fixed << setprecision(3) << cgpa
         << "  (Total credits across all semesters: " << totalCreditsAll << ")\n";

    cout << "=== End ===\n";
    return 0;
}

