#include <iostream>

class StudySession {
    int minutes{0};

public:
    StudySession() = default;

    explicit StudySession(int initial) {
        setMinutes(initial);
    }

    bool setMinutes(int value) {
        if (value < 0 || value > 180) {
            return false;
        }
        minutes = value;
        return true;
    }

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession morning;
    StudySession evening;
    int entered{0};

    std::cout << "Morning minutes (0 to 180): ";
    if (!(std::cin >> entered) || !morning.setMinutes(entered)) {
        std::cout << "Invalid morning duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    std::cout << "Evening minutes (0 to 180): ";
    if (!(std::cin >> entered) || !evening.setMinutes(entered)) {
        std::cout << "Invalid evening duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    std::cout << "Morning: " << morning.getMinutes() << '\n';
    std::cout << "Evening: " << evening.getMinutes() << '\n';
    std::cout << "Total: "
              << morning.getMinutes() + evening.getMinutes()
              << '\n';
    return 0;
}
