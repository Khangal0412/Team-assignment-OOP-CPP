// TimeBank_file.cpp
// File part of SkillBank - saving and loading members.txt 

#include "SkillBank.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// members.txt one member on each line:
// name|teaches|wants|credits|hoursTaught
// example: Mina Kim|guitar|python|2|0

// checks if a text is only numbers (like "12")
// i need this because stoi crashes if the text has letters
bool isNumberText(string text)
{
    if (text == "" || text.length() > 6)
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

// constructor - starts with nothing, then loads the old members from the file
TimeBank::TimeBank()
{
    count = 0;
    lessons = 0;
    totalHours = 0;

    loadFromFile();
}

// destructor - runs when the program closes, so it saves everything
TimeBank::~TimeBank()
{
    saveToFile();
    saveReport();

    cout << endl << "Saved " << count << " members to " << MEMBERS_FILE << endl;
}

// save all members into the file
void TimeBank::saveToFile() const
{
    ofstream file(MEMBERS_FILE);

    if (!file.is_open())
    {
        cout << "Could not open " << MEMBERS_FILE << " to save!" << endl;
        return;
    }

    // one line for each member, with | between the parts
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

// load the members from the file
void TimeBank::loadFromFile()
{
    ifstream file(MEMBERS_FILE);

    // no file = first time running, so just stay empty
    if (!file.is_open())
    {
        return;
    }

    count = 0;
    totalHours = 0;

    string line;
    int badLines = 0;

    while (getline(file, line))
    {
        // files from windows have a \r at the end, remove it
        if (line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line.erase(line.length() - 1);
        }

        // skip empty lines
        if (line == "")
        {
            continue;
        }

        // array is full, stop reading
        if (count >= MAX)
        {
            cout << "File has more than " << MAX << " members, ignoring the rest." << endl;
            break;
        }

        // cut the line into 5 parts at every |
        string part[5];
        int start = 0;
        bool good = true;

        for (int i = 0; i < 4; i++)
        {
            int bar = line.find('|', start);

            if (bar == -1)
            {
                // no | found, so the line is broken
                good = false;
                break;
            }

            part[i] = line.substr(start, bar - start);
            start = bar + 1;
        }

        if (good)
        {
            // the last part is everything after the last |
            part[4] = line.substr(start);
        }

        // check that the line is ok before using it
        if (!good || part[0] == "" || part[1] == "" || part[2] == ""
            || !isNumberText(part[3]) || !isNumberText(part[4]))
        {
            badLines++;
            continue;
        }

        // same name twice is not allowed
        if (hasMember(part[0]))
        {
            badLines++;
            continue;
        }

        // all good, change text to numbers and add the member
        int credits = stoi(part[3]);
        int hours = stoi(part[4]);

        members[count] = Member(part[0], toLower(part[1]), toLower(part[2]), credits, hours);
        count++;
        totalHours = totalHours + hours;
    }

    file.close();

    if (badLines > 0)
    {
        cout << "Skipped " << badLines << " bad line(s) in " << MEMBERS_FILE << endl;
    }
}
