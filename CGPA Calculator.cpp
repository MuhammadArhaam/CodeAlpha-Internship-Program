#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
struct Course 
{
    string name;
    double grade;
    int creditHours;
};
double gradeToPoints(const string& letterGrade)
{
    if (letterGrade == "A+" || letterGrade == "A")
        return 4.0;
    if (letterGrade == "A-")                         
        return 3.7;
    if (letterGrade == "B+")                         
        return 3.3;
    if (letterGrade == "B")                          
        return 3.0;
    if (letterGrade == "B-")                         
        return 2.7;
    if (letterGrade == "C+")                         
        return 2.3;
    if (letterGrade == "C")                          
        return 2.0;
    if (letterGrade == "C-")                         
        return 1.7;
    if (letterGrade == "D+")                         
        return 1.3;
    if (letterGrade == "D")                          
        return 1.0;
    if (letterGrade == "F")                          
        return 0.0;
    return -1;
}
void displayResult(const vector<Course>& courses)
{
    cout << "\n" << string(55, '=') << endl;
    cout << left << setw(20) << "Course" << setw(15) << "Grade Points" << setw(10) << "Credits" << setw(10) << "GP Earned" << endl;
    cout << string(55, '-') << endl;
    double totalPoints = 0;
    int totalCredits = 0;
    for (const auto& c : courses)
    {
        double earned = c.grade * c.creditHours;
        totalPoints += earned;
        totalCredits += c.creditHours;
        cout << left << setw(20) << c.name
            << setw(15) << fixed << setprecision(1) << c.grade
            << setw(10) << c.creditHours
            << setw(10) << fixed << setprecision(2) << earned << endl;
    }
    double gpa = (totalCredits > 0) ? totalPoints / totalCredits : 0.0;
    cout << string(55, '-') << endl;
    cout << left << setw(20) << "Total"
        << setw(15) << ""
        << setw(10) << totalCredits
        << setw(10) << fixed << setprecision(2) << totalPoints << endl;
    cout << string(55, '=') << endl;
    cout << "\n  >> Semester GPA / CGPA : " << fixed << setprecision(2) << gpa << " / 4.00\n" << endl;
    if (gpa >= 3.7) 
        cout << "  Remark : Outstanding! Keep it up." << endl;
    else if (gpa >= 3.0) 
        cout << "  Remark : Good standing." << endl;
    else if (gpa >= 2.0) 
        cout << "  Remark : Satisfactory — room to improve." << endl;
    else                 
        cout << "  Remark : Below average — consider academic support." << endl;
    cout << endl;
}
int main()
{
    cout << "         CGPA CALCULATOR    " << endl;
    int numCourses;
    cout << "Enter number of courses: ";
    while (!(cin >> numCourses) || numCourses <= 0) 
    {
        cout << "Invalid. Enter a positive integer: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();
    vector<Course> courses(numCourses);
    cout << "\nSupported grades: A+/A/A-  B+/B/B-  C+/C/C-  D+/D  F\n" << endl;
    for (int i = 0; i < numCourses; i++) 
    {
        cout << "--- Course " << (i + 1) << " ---" << endl;
        cout << "  Course name   : ";
        getline(cin, courses[i].name);
        string letterGrade;
        double gp = -1;
        while (gp < 0)
        {
            cout << "  Letter grade  : ";
            cin >> letterGrade;
            for (auto& ch : letterGrade) ch = toupper(ch);
            gp = gradeToPoints(letterGrade);
            if (gp < 0) 
                cout << "  Invalid grade. Try again.\n";
        }
        courses[i].grade = gp;
        cout << "  Credit hours  : ";
        while (!(cin >> courses[i].creditHours) || courses[i].creditHours <= 0) {
            cout << "  Invalid. Enter a positive integer: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();
        cout << endl;
    }
    displayResult(courses);
    return 0;
}