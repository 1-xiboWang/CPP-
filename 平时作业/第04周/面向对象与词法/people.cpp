#include <iostream>
#include <string>

class Person {
    std::string name;
    int age;
public:
    Person(std::string n, int a) : name(n), age(a) {}
    virtual ~Person() = default;
    void birthday() { ++age; }
    virtual void introduce() const { std::cout << name << ", age " << age; }
};

class Student : public Person {
    std::string major;
public:
    Student(std::string n, int a, std::string m) : Person(n, a), major(m) {}
    void introduce() const override {
        Person::introduce();
        std::cout << ", major: " << major;
    }
};

class Graduate : public Student {
public:
    using Student::Student;
    void introduce() const override {
        Student::introduce();
        std::cout << " (graduate)";
    }
};

struct Animal {
    virtual ~Animal() = default;
    virtual void speak() const = 0;
};
struct Cat : Animal { void speak() const override { std::cout << "meow\n"; } };
struct Dog : Animal { void speak() const override { std::cout << "woof\n"; } };

int main() {
    Graduate g("Li", 22, "AI");
    Person& p = g;
    p.birthday();
    p.introduce();
    std::cout << '\n';
    Cat c;
    Dog d;
    const Animal* zoo[] = {&c, &d};
    for (auto animal : zoo) animal->speak();
}
