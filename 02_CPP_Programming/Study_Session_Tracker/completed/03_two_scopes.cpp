#include <iostream>

namespace Morning { int minutes{25}; }
namespace Evening { int minutes{40}; }

int main() {
    std::cout << "Morning: " << Morning::minutes << "\n";
    std::cout << "Evening: " << Evening::minutes << "\n";
    return 0;
}
