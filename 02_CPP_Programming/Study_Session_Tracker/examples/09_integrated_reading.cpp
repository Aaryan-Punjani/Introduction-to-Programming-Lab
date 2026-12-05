#include <iostream>
#include <string>

struct ReadingSession {
    std::string title;
    int pages{0};
};

void addFive(int& pages) {
    pages += 5;
}

void show(ReadingSession session);

int main() {
    ReadingSession today{"C++ Notes", 0};
    std::cout << "Pages read? ";
    std::cin >> today.pages;
    show(today);
    addFive(today.pages);
    show(today);
    return 0;
}

void show(ReadingSession session) {
    std::cout << session.title << ": " << session.pages << " pages\n";
}
