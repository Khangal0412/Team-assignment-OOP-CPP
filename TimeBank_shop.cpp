// TimeBank_shop.cpp
// Buy credits with fake money
// Yesukhei

#include "SkillBank.h"
#include <iostream>
using namespace std;

// add bought credits (hours taught do not change)
void Member::addCredits(int amount) {
    if (amount > 0) {
        credits = credits + amount;
    }
}

// buy credits for one member, $10 = 1 credit
// returns true if it worked
bool TimeBank::buyCredits(int memberIndex, int dollars) {
    if (memberIndex < 0 || memberIndex >= count) {
        cout << "Member not found." << endl;
        return false;
    }

    if (dollars <= 0) {
        cout << "The amount must be more than $0." << endl;
        return false;
    }

    // only full credits, so 15 dollars is not allowed
    if (dollars % PRICE_PER_CREDIT != 0) {
        cout << "Please pay a multiple of $" << PRICE_PER_CREDIT
             << " ($" << PRICE_PER_CREDIT << " = 1 credit)." << endl;
        return false;
    }

    int newCredits = dollars / PRICE_PER_CREDIT;
    members[memberIndex].addCredits(newCredits);

    cout << "Paid $" << dollars << ": +" << newCredits << " credit(s). "
         << members[memberIndex].getName() << " now has "
         << members[memberIndex].getCredits() << " credit(s)." << endl;
    return true;
}