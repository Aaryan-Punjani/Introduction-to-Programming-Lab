#include <iostream>

void addFiveCopy(int pages) {
    pages += 5;
    std::cout << "Inside copy: " << pages << "\n";
}

void addFiveActual(int& pages) {
    pages += 5;
}

int main() {
    int read{12};
    addFiveCopy(read);
    std::cout << "After copy: " << read << "\n";
    addFiveActual(read);
    std::cout << "After reference: " << read << "\n";
    return 0;
}
