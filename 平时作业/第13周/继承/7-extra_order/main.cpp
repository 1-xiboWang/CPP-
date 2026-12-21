#include <iostream>

class BaseClass {
public:
    BaseClass() { std::cout << "BaseClass()\n"; }
    explicit BaseClass(int x) { std::cout << "BaseClass(" << x << ")\n"; }
    ~BaseClass() { std::cout << "~BaseClass()\n"; }
};

class DerivedClass : public BaseClass {
public:
    DerivedClass() { std::cout << "DerivedClass()\n"; }
    DerivedClass(int x, int y) : BaseClass(x) {
        std::cout << "DerivedClass(" << x << ", " << y << ")\n";
    }
    ~DerivedClass() { std::cout << "~DerivedClass()\n"; }
};

int main() {
    DerivedClass a;
    DerivedClass b(20, 30);
}
