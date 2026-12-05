#include <iostream>
#include <string>

struct StudySession {
    std::string subject;
    int minutes{0};
};

void addTen(int& minutes) {
    minutes += 10;
}

void showSession(StudySession session);

int main() {
    StudySession today{"C++", 0};
    std::cout << "Minutes studied? ";
    std::cin >> today.minutes;
    showSession(today);
    addTen(today.minutes);
    showSession(today);
    return 0;
}

void showSession(StudySession session) {
    std::cout << session.subject << ": " << session.minutes << " minutes\n";
}
