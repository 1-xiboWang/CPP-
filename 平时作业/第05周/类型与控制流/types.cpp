#include <array>
#include <iostream>

constexpr unsigned long long factorial(unsigned n) {
    return n == 0 ? 1 : n * factorial(n - 1);
}
constexpr unsigned long long pow(unsigned base, unsigned n) {
    return n == 0 ? 1 : base * pow(base, n - 1);
}
struct Shape { virtual ~Shape() = default; };
struct Circle : Shape { int radius = 3; };

int main() {
    char letter = 'A';
    int count = letter;           // char -> int
    double value = count;         // int -> double
    int truncated = 2.75;         // double -> int
    std::cout << count << ' ' << value << ' ' << truncated << '\n';
    std::cout << "mean = " << static_cast<double>(7) / 2 << '\n';

    Circle circle;
    Shape* shape = &circle;
    if (auto p = dynamic_cast<Circle*>(shape))
        std::cout << "radius = " << p->radius << '\n';
    Shape base;
    shape = &base;
    std::cout << "failed cast = " << (dynamic_cast<Circle*>(shape) == nullptr) << '\n';

    const int* observer = &count;
    *const_cast<int*>(observer) = 5;   // count 本身可写
    auto bytes = reinterpret_cast<unsigned char*>(&count);
    std::cout << "first byte = " << int(bytes[0]) << '\n';
    constexpr std::array<int, factorial(5)> a{};
    constexpr std::array<int, pow(2, 8)> b{};
    static_assert(a.size() == 120 && b.size() == 256);
    std::cout << "template sizes = " << a.size() << ' ' << b.size() << '\n';
}
