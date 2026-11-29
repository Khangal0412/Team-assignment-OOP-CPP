// test_member.cpp
// Checkpoint for Step 2 (Member class). Not part of the final program.
// Build:  g++ test_member.cpp Member.cpp -o test_member
// Run:    ./test_member

#include <iostream>
#include "SkillBank.h"

using namespace std;

// prints PASS or FAIL for one check
void check(string text, bool ok) {
    cout << (ok ? "PASS  " : "FAIL  ") << text << "\n";
}

int main() {
    Member empty;
    Member mina("Mina", "guitar", "python");
    Member loaded("Jun", "python", "guitar", 5, 3);

    // default constructor
    check("empty slot has no name", empty.getName() == "");
    check("empty slot has 0 credits", empty.getCredits() == 0);

    // new member
    check("new member has 2 credits", mina.getCredits() == WELCOME_CREDITS);
    check("new member has 0 hours taught", mina.getHours() == 0);
    check("getters return name, teach, want",
          mina.getName() == "Mina" && mina.getTeach() == "guitar" && mina.getWant() == "python");

    // the checkpoint from the plan: spend 1, earn 2 -> 3 credits and 2 hours
    mina.spend(1);
    mina.earn(2);
    check("spend(1) then earn(2) gives 3 credits", mina.getCredits() == 3);
    check("spend(1) then earn(2) gives 2 hours", mina.getHours() == 2);

    // canAfford
    Member bek("Bek", "chess", "piano");
    check("canAfford(5) is false with 2 credits", !bek.canAfford(5));
    check("canAfford(2) is true with 2 credits", bek.canAfford(2));

    // member loaded from the file
    check("loaded member keeps saved credits and hours",
          loaded.getCredits() == 5 && loaded.getHours() == 3);

    return 0;
}
