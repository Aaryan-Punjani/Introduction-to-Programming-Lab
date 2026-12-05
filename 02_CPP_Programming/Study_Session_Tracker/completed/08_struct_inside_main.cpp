#include <iostream>
#include <string>

int main() {
    struct StudySession {
        std::string subject;
        int minutes{0};
    };

    StudySession today{"C++", 25};
    std::cout << today.subject << ": " << today.minutes << " minutes\n";
    return 0;
}
