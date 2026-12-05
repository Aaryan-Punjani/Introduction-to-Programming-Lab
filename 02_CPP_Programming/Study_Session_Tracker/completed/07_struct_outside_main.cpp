#include <iostream>
#include <string>

struct StudySession {
    std::string subject;
    int minutes{0};
};

int main() {
    StudySession today{"C++", 25};
    std::cout << today.subject << ": " << today.minutes << " minutes\n";
    return 0;
}
