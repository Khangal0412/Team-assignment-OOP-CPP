// SkillBank.h
// Shared header: constants and the declarations of both classes.
// Owner: Aali Imran. Do not change this file without telling the whole team.
//
// Contract for the team (so that all files fit together):
//  - addMember() and bookLesson() print their own success or failure message
//    and return true / false. runApp() prints nothing about their result.
//  - findTeacher() and indexOf() only return a number (-1 = not found).
//  - runApp() calls saveToFile() after every successful add, booking and demo load.

#ifndef SKILLBANK_H
#define SKILLBANK_H

#include <string>

using namespace std;

// ---------- constants (agreed by the team) ----------
const int MAX = 50;                     // largest number of members in the array
const int WELCOME_CREDITS = 2;          // credits given to every new member
const string MEMBERS_FILE = "members.txt";
const string REPORT_FILE = "report.txt";
const int PRICE_PER_CREDIT = 10;        // $10 = 1 credit

// ---------- class Member (Member.cpp, Aali Imran) ----------
class Member {
private:
    string name;
    string teach;      // the skill this member teaches (lowercase)
    string want;       // the skill this member wants to learn (lowercase)
    int credits;       // hours the member can spend on learning
    int hoursTaught;   // hours the member has taught

public:
    Member();                                          // empty slot in the array
    Member(string memberName, string memberTeach,
           string memberWant);                         // new member: WELCOME_CREDITS, 0 hours
    Member(string memberName, string memberTeach, string memberWant,
           int savedCredits, int savedHours);          // member loaded from members.txt

    string getName() const;
    string getTeach() const;
    string getWant() const;
    int getCredits() const;
    int getHours() const;

    bool canAfford(int hours) const;   // true if credits >= hours
    void earn(int hours);              // adds credits and adds to hours taught
    void spend(int hours);             // removes credits
    void addCredits(int amount);       // TimeBank_shop.cpp (Yesukhei): adds bought credits
};

// ---------- class TimeBank ----------
class TimeBank {
private:
    Member members[MAX];   // the data of all members
    int count;             // how many members are in the array
    int lessons;           // how many lessons were booked
    int totalHours;        // hours taught in total

    int topTeacher() const;              // TimeBank_report.cpp (Yesukhei): index of the member
                                         // with the most hours taught, -1 if nobody taught
    bool hasMember(string name) const;   // TimeBank_data.cpp (Khangal): true if the name exists

public:
    TimeBank();    // TimeBank_file.cpp (Dastan): sets counters to 0, calls loadFromFile()
    ~TimeBank();   // TimeBank_file.cpp (Dastan): calls saveToFile() and saveReport(), prints a summary

    // TimeBank_data.cpp (Khangal)
    bool addMember(string name, string teaches, string wants);
    int indexOf(string name) const;
    void showMembers() const;
    void loadDemo();

    // TimeBank_match.cpp (Erkhembayar)
    int findTeacher(int learner) const;
    bool bookLesson(int learner, int hours);

    // TimeBank_file.cpp (Dastan)
    void saveToFile() const;
    void loadFromFile();

    // TimeBank_report.cpp (Yesukhei)
    void showStats() const;
    void saveReport() const;

    // TimeBank_shop.cpp (Yesukhei)
    bool buyCredits(int memberIndex, int dollars);

    // Small accessors for runApp() (Ali Imran). They are written here,
    // so nobody else has to implement them.
    int getCount() const { return count; }
    string getMemberName(int index) const { return members[index].getName(); }
};

// ---------- helper functions outside the classes ----------
string toLower(string s);   // TimeBank_match.cpp (Erkhembayar)
void showMenu();            // main.cpp (Ali Imran)
void runApp();              // main.cpp (Ali Imran)

#endif
