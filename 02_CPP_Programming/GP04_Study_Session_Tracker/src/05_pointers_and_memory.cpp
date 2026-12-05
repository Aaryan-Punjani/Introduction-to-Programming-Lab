#include <iostream>

class StudySession {
    int minutes;

public:
    StudySession(int value) : minutes(value) {}

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession local{35};
    StudySession* view = &local;  // Address of existing object.
    std::cout << "Local: " << view->getMinutes() << '\n';

    StudySession* extra = new StudySession{55};
    std::cout << "Dynamic: " << extra->getMinutes() << '\n';
    std::cout << "Same access: " << (*extra).getMinutes() << '\n';

    delete extra;     // Release exactly this new allocation.
    extra = nullptr;  // Do not access the released object.
    return 0;
}
