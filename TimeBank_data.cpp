#include "SkillBank.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>
#include <string>

using namespace std;

//Checkinf if member exists
bool TimeBank::hasMember(string name) const{
    for(int i = 0; i < count; i++){
        if(members[i].getName() == name){
            return true;
        }
    }
    return false;
}

bool TimeBank::addMember(string name, string teaches, string wants){ // counting members, rejecting duplicates
   //Reject empty name
    if(name.find_first_not_of(" \t\n\r") == string::npos){
        cout << "Name cannot be empty" << endl;
        return false;
    }

    // Reject empty teaching skill
    if(teaches.find_first_not_of(" \t\n\r") == string::npos){
    cout << "Teaching skill cannot be empty" << endl;
    return false;
    }

    // Reject empty learning skill
    if(wants.find_first_not_of(" \t\n\r") == string::npos){
    cout << "Learning skill cannot be empty" << endl;
    return false;
    }

    //Reject duplicate names
    if(hasMember(name)){
        cout << "This member already exists" << endl;
        return false;
    }

    //Check maximum capacity
    if(count >= MAX){
        cout << "Members cannot be more 50" << endl;
        return false;
    }

    //Create and store a new member
    members[count] = Member(name, toLower(teaches), toLower(wants));
    count++;
    cout << "Member added successfully" << endl;
    return true;
}

    int TimeBank::indexOf(string name) const{
        for(int i = 0; i < count; i++){
            if(members[i].getName() == name){
                return i;
            }
        }
        return -1;
    }

// display all registered members
void TimeBank::showMembers() const{
    if(count == 0){
        cout << "There is no member to show" << endl;
        return;
    }
        cout << "\n";
        cout << left
             << setw(5) << "No"
             << setw(22) << "Name"
             << setw(15) << "Teaches"
             << setw(15) << "Wants"
             << setw(10) << "Credits"
             << setw(10) << "Hours" << endl;

        cout << string(77, '-') << endl;

             for(int i = 0; i < count; i++){
                cout << setw(5) << i + 1
                     << setw(22) << members[i].getName()
                     << setw(15) << members[i].getTeach()
                     << setw(15) << members[i].getWant()
                     << setw(10) << members[i].getCredits()
                     << setw(10) << members[i].getHours() << endl;
             }

    }

// Load 4 demos
void TimeBank::loadDemo(){
    int counter = 0;

    Member demo[4] = {
        {"Mina Kim", "guitar", "python"},
        {"Jun Park", "python", "guitar"},
        {"Sara Lee", "korean", "english"},
        {"Alex", "english", "korean"}
    };
        
    for(int i = 0; i < 4; i++) {

        // Skip members who already exist
        if(hasMember(demo[i].getName())) {
            continue;
        }
                //Check array capacity
                if(count >= MAX){
                    cout << "Maximum member limit exceeded" << endl;
                    break;
                }
                //add demo member
                members[count] = demo[i]; //add demo member
                count += 1;
                counter++;
}
    cout << "Demo loading finished. Added " << counter << " new members successfully" << endl;
}
