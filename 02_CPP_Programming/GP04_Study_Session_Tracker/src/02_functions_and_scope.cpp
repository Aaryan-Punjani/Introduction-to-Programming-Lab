#include <iostream>
#include <string>

struct StudySession {  // Type visible to both functions.
    std::string subject;
    int minutes;
};

void changeCopy(StudySession session) {
    session.minutes += 10;  // Changes only the copy.
}

void addFive(StudySession& session);  // Prototype.

int main() {
    StudySession today{"C++", 40};  // Local object.
    changeCopy(today);
    std::cout << "After copy: " << today.minutes << '\n';
    addFive(today);
    std::cout << "After reference: " << today.minutes << '\n';
    return 0;
}

void addFive(StudySession& session) {
    session.minutes += 10;  // Changes the caller's object.
}
