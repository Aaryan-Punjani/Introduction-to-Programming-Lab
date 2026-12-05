#include <iostream>

class StudySession {
    int minutes{0};

public:
    StudySession(int initial) {  // Constructor: no return type.
        setMinutes(initial);
    }

    void setMinutes(int value) {
        if (value >= 0 && value <= 180) {
            minutes = value;
        }
    }

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession morning{25};
    StudySession evening{40};
    morning.setMinutes(30);
    evening.setMinutes(50);
    morning.setMinutes(-5);
    std::cout << "Morning: " << morning.getMinutes() << '\n';
    std::cout << "Evening: " << evening.getMinutes() << '\n';
    std::cout << "Total: "
              << morning.getMinutes() + evening.getMinutes()
              << '\n';
    return 0;
}
