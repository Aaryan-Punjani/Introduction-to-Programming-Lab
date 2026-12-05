#include <iostream>

class StudySession {
    int minutes{0};  // Private by default in a class.

public:
    bool setMinutes(int value) {
        if (value < 0 || value > 180) {
            return false;  // Leave the old value unchanged.
        }
        minutes = value;
        return true;
    }

    int getMinutes() const {
        return minutes;  // Read without changing the object.
    }
};

int main() {
    StudySession today;
    int entered;
    std::cout << "Enter minutes (0 to 180): ";
    if (!(std::cin >> entered)) {  // Reject non-integer input.
        std::cout << "Input must be an integer.\n";
        return 1;
    }
    if (!today.setMinutes(entered)) {
        std::cout << "Duration rejected.\n";
    }
    std::cout << "Stored minutes: " << today.getMinutes() << '\n';
    return 0;
}
