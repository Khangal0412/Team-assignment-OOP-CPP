// TimeBank_file.cpp
// Requirement 1: FILE handling (ifstream and ofstream on members.txt)
// Owner: Pizdastan
//
// Format of members.txt: one member per line, fields split by '|'
//   name|teaches|wants|credits|hoursTaught
//   Mina Kim|guitar|python|2|0

#include "SkillBank.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Helper function: returns true if the text is only digits, like "123".
// We check this before stoi(), because stoi("abc") would crash the program.
bool isNumberText(string text)
{
    if (text.length() == 0 || text.length() > 6)
    {
        return false;
    }
    for (int i = 0; i < text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }
    return true;
}

// Constructor: runs when the TimeBank object is created.
// It starts empty, then loads the saved members from the file.
TimeBank::TimeBank()
{
    count = 0;
    lessons = 0;
    totalHours = 0;
    loadFromFile();
}

// Destructor: runs automatically when the program ends.
// It saves the members and writes the report.
TimeBank::~TimeBank()
{
    saveToFile();
    saveReport();
    cout << "\nSaved " << count << " member(s) to " << MEMBERS_FILE << endl;
}

// Write all members to members.txt (ofstream = output file stream)
void TimeBank::saveToFile() const
{
    ofstream file(MEMBERS_FILE);

    if (!file.is_open())
    {
        cout << "Error: cannot open " << MEMBERS_FILE << " for saving." << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        file << members[i].getName() << "|"
             << members[i].getTeach() << "|"
             << members[i].getWant() << "|"
             << members[i].getCredits() << "|"
             << members[i].getHours() << endl;
    }

    file.close();
}

// Read all members from members.txt (ifstream = input file stream)
void TimeBank::loadFromFile()
{
    ifstream file(MEMBERS_FILE);

    // If the file does not exist (first run), just keep the bank empty.
    if (!file.is_open())
    {
        return;
    }

    count = 0;
    totalHours = 0;

    string line;
    int skipped = 0;

    while (getline(file, line))
    {
        // Windows files end lines with '\r'. Remove it if it is there.
        if (line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line.erase(line.length() - 1);
        }

        // Ignore empty lines
        if (line == "")
        {
            continue;
        }

        // Never go past the end of the array
        if (count >= MAX)
        {
            cout << "Warning: file has more than " << MAX
                 << " members. The rest are ignored." << endl;
            break;
        }

        // Split the line at each '|' into 5 parts
        string part[5];
        int start = 0;        // where the current part begins
        bool lineOk = true;

        for (int i = 0; i < 4; i++)
        {
            int bar = line.find('|', start);   // position of the next '|'
            if (bar == -1)                     // not found: line is too short
            {
                lineOk = false;
                break;
            }
            part[i] = line.substr(start, bar - start);
            start = bar + 1;
        }

        if (lineOk)
        {
            part[4] = line.substr(start);      // everything after the last '|'
        }

        // Check the parts before using them
        if (!lineOk || part[0] == "" || part[1] == "" || part[2] == ""
            || !isNumberText(part[3]) || !isNumberText(part[4]))
        {
            skipped++;
            continue;              // skip this broken line
        }

        // Names must be unique, so skip a name we already have
        if (hasMember(part[0]))
        {
            skipped++;
            continue;
        }

        // Everything is fine: convert the numbers and store the member
        int credits = stoi(part[3]);
        int hours = stoi(part[4]);

        members[count] = Member(part[0], toLower(part[1]), toLower(part[2]),
                                credits, hours);
        count++;
        totalHours = totalHours + hours;
    }

    file.close();

    if (skipped > 0)
    {
        cout << "Warning: skipped " << skipped << " broken line(s) in "
             << MEMBERS_FILE << endl;
    }
}
