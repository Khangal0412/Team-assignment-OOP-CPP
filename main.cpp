// main.cpp
// The menu and the main loop of SkillBank.
// Owner: Ali Imran. Contains: showMenu(), runApp(), main().
//
// All input is read with getline, so reading numbers and names never
// mixes cin >> and getline (the "skipped input" problem).

#include <iostream>
#include <string>
#include "SkillBank.h"

// "static" means: these helpers are visible only in this file.

// Prints the prompt and reads one line. Removes spaces at the start and the end.
static string readLine(string prompt) {
    string line;

    cout << prompt;
    getline(cin, line);

    while (!line.empty() && (line[0] == ' ' || line[0] == '\t')) {
        line.erase(0, 1);
    }
    while (!line.empty() && (line[line.length() - 1] == ' ' ||
                             line[line.length() - 1] == '\t' ||
                             line[line.length() - 1] == '\r')) {
        line.erase(line.length() - 1, 1);
    }
    return line;
}

// Prints the prompt and reads a whole number (0 or more).
// Returns -1 if the input is empty, has letters, or is negative.
static int readInt(string prompt) {
    string line = readLine(prompt);

    if (line.empty() || line.length() > 6) {
        return -1;
    }
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] < '0' || line[i] > '9') {
            return -1;
        }
    }
    return stoi(line);
}

void showMenu() {
    cout << "\n1. Add a member\n";
    cout << "2. Show all members\n";
    cout << "3. Find a teacher for a member\n";
    cout << "4. Book a lesson\n";
    cout << "5. Show statistics\n";
    cout << "6. Save report now\n";
    cout << "7. Load demo members\n";
    cout << "8. Buy credits ($" << PRICE_PER_CREDIT << " = 1 credit)\n";
    cout << "0. Save and exit\n";
}

// Creates the TimeBank object and runs the menu loop.
// The object is destroyed when this function ends, so the destructor
// saves members.txt and report.txt.
void runApp() {
    TimeBank bank;
    bool running = true;

    while (running) {
        showMenu();
        int choice = readInt("> ");

        if (!cin) {
            break;   // the input has ended
        }

        switch (choice) {
            case 1: {
                string name = readLine("Name: ");
                string teaches = readLine("Skill you teach: ");
                string wants = readLine("Skill you want to learn: ");

                if (name.empty() || teaches.empty() || wants.empty()) {
                    cout << "Name and skills cannot be empty.\n";
                } else if (bank.addMember(name, teaches, wants)) {
                    bank.saveToFile();
                }
                break;
            }
            case 2:
                bank.showMembers();
                break;
            case 3: {
                string name = readLine("Member name: ");
                int learner = bank.indexOf(name);

                if (learner == -1) {
                    cout << "Member not found.\n";
                } else {
                    int teacher = bank.findTeacher(learner);
                    if (teacher == -1) {
                        cout << "No teacher found.\n";
                    } else {
                        cout << "Best teacher for " << name << ": "
                             << bank.getMemberName(teacher) << "\n";
                    }
                }
                break;
            }
            case 4: {
                string name = readLine("Learner name: ");
                int learner = bank.indexOf(name);

                if (learner == -1) {
                    cout << "Member not found.\n";
                } else {
                    int hours = readInt("Hours: ");
                    if (hours < 1) {
                        cout << "Hours must be a whole number above 0.\n";
                    } else if (bank.bookLesson(learner, hours)) {
                        bank.saveToFile();
                    }
                }
                break;
            }
            case 5:
                bank.showStats();
                break;
            case 6:
                bank.saveReport();
                break;
            case 7:
                bank.loadDemo();
                bank.saveToFile();
                break;
            case 8: {
                string name = readLine("Member name: ");
                int member = bank.indexOf(name);

                if (member == -1) {
                    cout << "Member not found.\n";
                } else {
                    int dollars = readInt("Amount in dollars: ");
                    if (dollars < 1) {
                        cout << "Amount must be a whole number above 0.\n";
                    } else if (bank.buyCredits(member, dollars)) {
                        bank.saveToFile();
                    }
                }
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Please type a number from 0 to 8.\n";
                break;
        }
    }
}   // <- bank is destroyed here: ~TimeBank() runs

int main() {
    cout << "=====================================\n";
    cout << "            S K I L L B A N K        \n";
    cout << "   teach an hour, learn an hour      \n";
    cout << "=====================================\n";

    runApp();

    cout << "Goodbye!\n";
    return 0;
}
