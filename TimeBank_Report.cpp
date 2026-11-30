// TimeBank_report.cpp
// Report generation 
// Yesukhei

#include "SkillBank.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// find the member who taught the most hours
// returns -1 if there are no members or nobody taught yet
int TimeBank::topTeacher() const {
    if (count == 0) {
        return -1;
    }

    int best = 0;
    for (int i = 1; i < count; i++) {
        if (members[i].getHours() > members[best].getHours()) {
            best = i;
        }
    }

    if (members[best].getHours() == 0) {
        return -1;
    }
    return best;
}

// prints the report to the screen (cout) or to a file (ofstream)
// so showStats and saveReport use the same code
void printReport(ostream& out, const Member list[], int n, int lessons, int top) {
    out << "SKILLBANK REPORT" << endl;
    out << string(65, '=') << endl;

    if (n == 0) {
        out << "No members yet." << endl;
        return;
    }

    // table heading
    out << left << setw(4) << "No"
        << setw(20) << "Name"
        << setw(12) << "Teaches"
        << setw(12) << "Wants"
        << setw(9) << "Credits"
        << setw(8) << "Hours" << endl;
    out << string(65, '-') << endl;

    int sumHours = 0;
    int sumCredits = 0;

    // one line for each member
    for (int i = 0; i < n; i++) {
        out << left << setw(4) << i + 1
            << setw(20) << list[i].getName().substr(0, 19)
            << setw(12) << list[i].getTeach()
            << setw(12) << list[i].getWant()
            << setw(9) << list[i].getCredits()
            << setw(8) << list[i].getHours() << endl;

        sumHours = sumHours + list[i].getHours();
        sumCredits = sumCredits + list[i].getCredits();
    }

    out << string(65, '-') << endl;

    // totals
    out << "Members: " << n << endl;
    out << "Total hours taught: " << sumHours << endl;
    out << "Total credits: " << sumCredits << endl;
    out << "Lessons this session: " << lessons << endl;

    if (top == -1) {
        out << "Top teacher: none yet" << endl;
    } else {
        out << "Top teacher: " << list[top].getName()
            << " (" << list[top].getHours() << " hours)" << endl;
    }
}

// show the report on the screen
void TimeBank::showStats() const {
    cout << endl;
    printReport(cout, members, count, lessons, topTeacher());
    cout << endl;
}

// write the report to report.txt
void TimeBank::saveReport() const {
    ofstream file(REPORT_FILE);

    if (!file.is_open()) {
        cout << "Error: cannot open " << REPORT_FILE << " for saving." << endl;
        return;
    }

    printReport(file, members, count, lessons, topTeacher());
    file.close();
}
