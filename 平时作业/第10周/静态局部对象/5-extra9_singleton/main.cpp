#include <iostream>

class Counter {
    int count = 0;
    Counter() = default;

public:
    Counter(const Counter&) = delete;
    Counter& operator=(const Counter&) = delete;

    static Counter& instance() {
        static Counter one;
        return one;
    }

    void add() { ++count; }
    int value() const { return count; }
};

int main() {
    Counter& a = Counter::instance();
    Counter& b = Counter::instance();
    a.add();
    b.add();
    std::cout << std::boolalpha << "same object: " << (&a == &b) << '\n';
    std::cout << "a=" << a.value() << " b=" << b.value() << '\n';
}
