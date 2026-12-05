#include <iostream>
#include <string>

int main() {
    struct Practice {
        std::string topic;
        int minutes{0};
    };

    Practice today{"Typing", 15};
    std::cout << today.topic << ": " << today.minutes << " minutes\n";
    return 0;
}
