#include <iostream>  // Provides cin and cout.
#include <string>    // Provides the string text type.

struct StudySession {
    std::string subject;
    int minutes;
};  // A type definition ends with a semicolon.

int main() {
    StudySession today{"Mathematics", 40};
    StudySession evening{"Physics", 15};
    std::cout << "Subject: " << today.subject << '\n';
    std::cout << "Minutes: " << today.minutes << '\n';
    std::cout << "Evening subject: " << evening.subject << '\n';
    std::cout << "Evening minutes: " << evening.minutes << '\n';
    return 0;
}
