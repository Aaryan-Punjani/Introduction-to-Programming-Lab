#include <iostream>

int square(int value);

int main() {
    std::cout << "Square: " << square(4) << "\n";
    return 0;
}

int square(int value) {
    return value * value;
}
