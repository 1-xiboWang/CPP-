#include <array>
#include <cassert>
#include <iomanip>
#include <iostream>

constexpr double calArea(double radius) {
    return 3.14159265358979 * radius * radius;
}
static_assert(calArea(5) > 78.53 && calArea(5) < 78.54);

constexpr int countPrimes() {
    std::array<bool, 101> composite{};
    int count = 0;
    for (int i = 2; i <= 100; ++i) {
        if (composite[i]) continue;
        ++count;
        for (int j = i*i; j <= 100; j += i) composite[j] = true;
    }
    return count;
}
static_assert(countPrimes() == 25);

namespace defaults {
double getVolume(double length = 1, double width = 1, double height = 1) {
    return length * width * height;
}
}
namespace overloads {
double getVolume(double l, double w, double h) { return l * w * h; }
double getVolume(double l, double w) { return getVolume(l,w,1); }
double getVolume(double l) { return getVolume(l,1,1); }
double getVolume() { return getVolume(1,1,1); }
}

// 十进制定点数。下标 0 为整数部分，之后是小数点后的 62 位。
using Digits = std::array<int,63>;

constexpr Digits divide(Digits a, int d) {
    int carry = 0;
    for (int &digit : a) {
        int value = carry * 10 + digit;
        digit = value / d;
        carry = value % d;
    }
    return a;
}

// 本题只对结果非负的数做加减。
constexpr Digits combine(Digits a, int factor, const Digits &b) {
    for (int i = int(a.size()) - 1; i >= 0; --i) {
        a[i] += factor * b[i];
        if (i > 0) {
            int r = (a[i] % 10 + 10) % 10;
            a[i-1] += (a[i] - r) / 10;
            a[i] = r;
        }
    }
    return a;
}

constexpr Digits atanInverse(int d) {
    Digits sum{};
    Digits power = divide(Digits{1}, d);
    for (int k = 0; k < 48; ++k) {
        sum = combine(sum, k % 2 == 0 ? 1 : -1, divide(power, 2*k+1));
        power = divide(power, d*d);
    }
    return sum;
}

constexpr Digits pi = combine(combine(Digits{}, 16, atanInverse(5)), -4, atanInverse(239));
static_assert(pi[0] == 3 && pi[1] == 1 && pi[2] == 4 && pi[50] == 0 && pi[51] == 5);

int main() {
    std::cout << "calArea(5) = " << std::setprecision(12) << calArea(5) << '\n';
    std::cout << "Primes in [1,100]: " << countPrimes() << '\n';
    std::array<double,4> a{defaults::getVolume(), defaults::getVolume(2),
                           defaults::getVolume(2,3), defaults::getVolume(2,3,4)};
    std::array<double,4> b{overloads::getVolume(), overloads::getVolume(2),
                           overloads::getVolume(2,3), overloads::getVolume(2,3,4)};
    assert(a == b);
    std::cout << "getVolume, both versions:";
    for (double v : a) std::cout << ' ' << v;
    std::cout << "\nPi (50 places, rounded) = " << pi[0] << '.';
    for (int i = 1; i <= 50; ++i) std::cout << pi[i] + (i == 50 && pi[51] >= 5);
    std::cout << '\n';
}
