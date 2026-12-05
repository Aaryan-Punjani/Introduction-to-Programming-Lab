#include <iostream>

void addTenCopy(int minutes) {
    minutes += 10;
}

void addTenActual(int& minutes) {
    minutes += 10;
}

int main() {
    int studied{25};
    std::cout << "Start: " << studied << "\n";
    addTenCopy(studied);
    std::cout << "After copy: " << studied << "\n";
    addTenActual(studied);
    std::cout << "After reference: " << studied << "\n";
    return 0;
}
