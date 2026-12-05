#include <iostream>

class StudySession {
    int minutes{0};

public:
    explicit StudySession(int value) : minutes(value) {}

    int getMinutes() const { return minutes; }
};

int main() {
    int entered{0};
    std::cout << "Enter minutes (0 to 180): ";
    if (!(std::cin >> entered) || entered < 0 || entered > 180) {
        std::cout << "Invalid duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    StudySession* session = new StudySession{entered};
    std::cout << "Dynamic session minutes: " << session->getMinutes() << '\n';

    delete session;
    session = nullptr;
    std::cout << "Object released safely.\n";
    return 0;
}
