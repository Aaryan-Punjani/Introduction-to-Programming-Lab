#include <iostream>

namespace First { int score{10}; }
namespace Second { int score{20}; }

int main() {
    std::cout << "First: " << First::score << "\n";
    std::cout << "Second: " << Second::score << "\n";
    return 0;
}
