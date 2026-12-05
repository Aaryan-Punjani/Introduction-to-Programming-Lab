#include <iostream>

void addTenCopy(int minutes) {
    minutes += 10;
}

// TODO 1: Define void addTenActual(int& minutes).

int main() {
    int studied{25};
    std::cout << "Start: " << studied << "\n";
    addTenCopy(studied);
    std::cout << "After copy: " << studied << "\n";
    // TODO 2: Call addTenActual(studied), then print the value.
    return 0;
}
