// TimeBank_match.cpp - matching and booking (Erkhembayar)

#include "SkillBank.h"
#include <iostream>
#include <cctype>

string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

int TimeBank::findTeacher(int learner) const {
    if (learner < 0 || learner >= count)
        return -1;

    string want = toLower(members[learner].getWant());
    string teach = toLower(members[learner].getTeach());

    // perfect swap
    for (int i = 0; i < count; i++) {
        if (i == learner)
            continue;
        if (toLower(members[i].getTeach()) == want && toLower(members[i].getWant()) == teach)
            return i;
    }

    // any teacher
    for (int i = 0; i < count; i++) {
        if (i == learner)
            continue;
        if (toLower(members[i].getTeach()) == want)
            return i;
    }

    return -1;
}

bool TimeBank::bookLesson(int learner, int hours) {
    if (learner < 0 || learner >= count) {
        cout << "Member not found.\n";
        return false;
    }
    if (hours <= 0) {
        cout << "Hours must be more than 0.\n";
        return false;
    }

    int teacher = findTeacher(learner);
    if (teacher == -1) {
        cout << "Sorry, nobody teaches " << members[learner].getWant() << " yet.\n";
        return false;
    }

    if (!members[learner].canAfford(hours)) {
        cout << "Not enough credits. " << members[learner].getName()
             << " has " << members[learner].getCredits() << ".\n";
        return false;
    }

    members[learner].spend(hours);
    members[teacher].earn(hours);
    lessons++;
    totalHours += hours;

    cout << members[teacher].getName() << " will teach " << members[learner].getName()
         << " " << members[learner].getWant() << " for " << hours << " hour(s).\n";

    return true;
}
