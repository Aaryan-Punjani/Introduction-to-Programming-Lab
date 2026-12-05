#include <iostream>

int triple(int value) {
    return value * 3;
}

int main() {
    int number{4};
    std::cout << "Triple: " << triple(number) << "\n";
    return 0;
}
