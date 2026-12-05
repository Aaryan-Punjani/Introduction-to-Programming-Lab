#include <iostream>
#include <string>

struct Book {
    std::string title;
    int pages{0};
};

int main() {
    Book current{"C++ Notes", 20};
    std::cout << current.title << ": " << current.pages << " pages\n";
    return 0;
}
