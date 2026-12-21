#include <iostream>

class Base {
public:
    void Display() const { std::cout << "Base::Display()\n"; }
    virtual void Print() const { std::cout << "Base::Print()\n"; }
    virtual ~Base() = default;
};

class Derived : public Base {
public:
    void Display() const { std::cout << "Derived::Display()\n"; }
    void Print() const override { std::cout << "Derived::Print()\n"; }
};

int main() {
    Base base;
    Derived derived;
    Base* b = &base;
    Derived* d = &derived;

    b->Display();
    b->Print();
    d->Display();
    d->Print();

    b = d;
    b->Display();
    b->Print();
    d->Display();
    d->Print();
}
