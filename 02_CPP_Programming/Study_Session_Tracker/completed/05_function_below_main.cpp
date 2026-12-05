#include <iostream>

int doubled(int minutes);

int main() {
    int minutes{0};
    std::cout << "Minutes studied? ";
    std::cin >> minutes;
    std::cout << "Doubled: " << doubled(minutes) << "\n";
    return 0;
}

int doubled(int minutes) {
    return minutes * 2;
}
