// Member.cpp
// The Member class: one member of the time bank.
// Owner: Aali Imran.

#include "SkillBank.h"

// Default constructor: an empty slot in the array.
Member::Member() {
    name = "";
    teach = "";
    want = "";
    credits = 0;
    hoursTaught = 0;
}

// Constructor for a new member: gets the welcome credits and 0 hours taught.
Member::Member(string memberName, string memberTeach, string memberWant) {
    name = memberName;
    teach = memberTeach;
    want = memberWant;
    credits = WELCOME_CREDITS;
    hoursTaught = 0;
}

// Constructor for a member loaded from members.txt (saved credits and hours).
Member::Member(string memberName, string memberTeach, string memberWant,
               int savedCredits, int savedHours) {
    name = memberName;
    teach = memberTeach;
    want = memberWant;
    credits = savedCredits;
    hoursTaught = savedHours;
}

// ---------- getters ----------

string Member::getName() const {
    return name;
}

string Member::getTeach() const {
    return teach;
}

string Member::getWant() const {
    return want;
}

int Member::getCredits() const {
    return credits;
}

int Member::getHours() const {
    return hoursTaught;
}

// ---------- credits ----------

// True if the member has enough credits to learn for this many hours.
bool Member::canAfford(int hours) const {
    return credits >= hours;
}

// The member taught a lesson: +credits and +hours taught.
void Member::earn(int hours) {
    credits = credits + hours;
    hoursTaught = hoursTaught + hours;
}

// The member learned a lesson: -credits.
void Member::spend(int hours) {
    credits = credits - hours;
}
