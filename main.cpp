// main.cpp
// The menu and the main loop of SkillBank.
// Owner: Ali Imran. Contains: showMenu(), runApp(), main().
//
// All input is read with getline, so reading numbers and names never
// mixes cin >> and getline (the "skipped input" problem).

#include <iostream>
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "SkillBank.h"

// ANSI color codes (only used for the look of the menu)
static const string RESET = "\033[0m";
static const string BOLD = "\033[1m";
static const string CYAN = "\033[36m";
static const string GREEN = "\033[32m";
static const string YELLOW = "\033[33m";
static const string DIM = "\033[2m";
static const string RED = "\033[31m";

// Windows terminals need this switched on once to show colors.
static void enableColors() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);            // UTF-8, for the box characters
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode)) {
        SetConsoleMode(out, mode | 0x0004);   // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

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

// Prints one menu row, padded so the right border lines up.
static void menuRow(string key, string text) {
    const int INNER = 37;                 // visible characters between the borders
    int used = 2 + (int)key.length() + 2 + (int)text.length();
    string padding(INNER - used > 0 ? INNER - used : 0, ' ');

    cout << CYAN << "│" << RESET << "  " << YELLOW << BOLD << key << RESET
         << "  " << text << padding << CYAN << "│" << RESET << "\n";
}

// A horizontal line made of n box characters.
static string hline(int n) {
    string out;
    for (int i = 0; i < n; i++) {
        out += "─";
    }
    return out;
}

// Prints an error message in red.
static void fail(string message) {
    cout << RED << "  ✖ " << message << RESET << "\n";
}

// One-line status above the menu.
static void showStatus(const TimeBank& bank) {
    cout << "\n" << DIM << "  " << bank.getCount() << " member(s) in the bank" << RESET << "\n";
}

void showMenu() {
    cout << CYAN << "╭" << hline(15) << " " << BOLD << "MENU" << RESET << CYAN << " "
         << hline(16) << "╮" << RESET << "\n";
    menuRow("1", "Add a member");
    menuRow("2", "Show all members");
    menuRow("3", "Find a teacher for a member");
    menuRow("4", "Book a lesson");
    menuRow("5", "Show statistics");
    menuRow("6", "Save report now");
    menuRow("7", "Load demo members");
    menuRow("8", "Buy credits ($" + to_string(PRICE_PER_CREDIT) + " = 1 credit)");
    menuRow("0", "Save and exit");
    cout << CYAN << "╰" << hline(37) << "╯" << RESET << "\n";
}

// Creates the TimeBank object and runs the menu loop.
// The object is destroyed when this function ends, so the destructor
// saves members.txt and report.txt.
void runApp() {
    TimeBank bank;
    bool running = true;

    while (running) {
        showStatus(bank);
        showMenu();
        cout << YELLOW << BOLD;
        int choice = readInt("> ");
        cout << RESET;

        if (!cin) {
            break;   // the input has ended
        }

        switch (choice) {
            case 1: {
                string name = readLine("Name: ");
                string teaches = readLine("Skill you teach: ");
                string wants = readLine("Skill you want to learn: ");

                if (name.empty() || teaches.empty() || wants.empty()) {
                    fail("Name and skills cannot be empty.");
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
                    fail("Member not found.");
                } else {
                    int teacher = bank.findTeacher(learner);
                    if (teacher == -1) {
                        fail("No teacher found.");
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
                    fail("Member not found.");
                } else {
                    int hours = readInt("Hours: ");
                    if (hours < 1) {
                        fail("Hours must be a whole number above 0.");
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
                    fail("Member not found.");
                } else {
                    int dollars = readInt("Amount in dollars: ");
                    if (dollars < 1) {
                        fail("Amount must be a whole number above 0.");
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
                fail("Please type a number from 0 to 8.");
                break;
        }
    }
}   // <- bank is destroyed here: ~TimeBank() runs

// Big title in block letters. Every row has its own color (cyan -> blue gradient).
static void showBanner() {
    const string art[6] = {
        R"(███████╗██╗  ██╗██╗██╗     ██╗     ██████╗  █████╗ ███╗   ██╗██╗  ██╗)",
        R"(██╔════╝██║ ██╔╝██║██║     ██║     ██╔══██╗██╔══██╗████╗  ██║██║ ██╔╝)",
        R"(███████╗█████╔╝ ██║██║     ██║     ██████╔╝███████║██╔██╗ ██║█████╔╝ )",
        R"(╚════██║██╔═██╗ ██║██║     ██║     ██╔══██╗██╔══██║██║╚██╗██║██╔═██╗ )",
        R"(███████║██║  ██╗██║███████╗███████╗██████╔╝██║  ██║██║ ╚████║██║  ██╗)",
        R"(╚══════╝╚═╝  ╚═╝╚═╝╚══════╝╚══════╝╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝  ╚═╝)"
    };
    const int gradient[6] = {51, 45, 39, 33, 27, 21};   // 256-color codes

    cout << "\n";
    for (int i = 0; i < 6; i++) {
        cout << "\033[38;5;" << gradient[i] << "m" << BOLD << art[i] << RESET << "\n";
    }
    cout << "\n" << DIM << "   " << hline(20) << RESET
         << "  " << YELLOW << BOLD << "teach an hour" << RESET
         << DIM << "  \xE2\x80\xA2  " << RESET
         << GREEN << BOLD << "learn an hour" << RESET
         << "  " << DIM << hline(20) << RESET << "\n";
}

int main() {
    enableColors();

    showBanner();

    runApp();

    cout << GREEN << "Goodbye!" << RESET << "\n";
    return 0;
}
