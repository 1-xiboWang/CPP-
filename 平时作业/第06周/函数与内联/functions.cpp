#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

namespace basic {
int max(int a, int b) { return a > b ? a : b; }
int min(int a, int b) { return a < b ? a : b; }
void swap(int &a, int &b) {
    int t = a;
    a = b;
    b = t;
}

unsigned long long factorial(int n) {
    if (n < 0 || n > 20) throw std::out_of_range("factorial");
    return n == 0 ? 1 : n * factorial(n - 1);
}
}

namespace generic {
template<class T> T max(T a, T b) { return a < b ? b : a; }
template<class T> T min(T a, T b) { return b < a ? b : a; }
template<class T> void swap(T &a, T &b) {
    T t = a;
    a = b;
    b = t;
}

// n! 不超过 20!，可选择浮点或 64 位无符号整数作结果类型。
template<class T> T factorial(int n) {
    if (n < 0 || n > 20) throw std::out_of_range("factorial");
    T product = 1;
    for (int i = 2; i <= n; ++i) product *= i;
    return product;
}
}

void byValue(int x) { ++x; }
void byReference(int &x) { ++x; }
void byPointer(int *p) { if (p) ++*p; }

void print_func(std::initializer_list<int> nums) {
    for (auto it = nums.begin(); it != nums.end(); ++it)
        std::cout << (it == nums.begin() ? "" : " ") << *it;
    std::cout << '\n';
}

// 金额以分为单位。乘数表示件数，示例金额与运算结果均在 long long 范围内。
class Money {
    long long cents;
public:
    explicit Money(long long value) : cents(value) {}
    Money operator+(Money rhs) const { return Money(cents + rhs.cents); }
    Money operator-(Money rhs) const { return Money(cents - rhs.cents); }
    Money operator*(int count) const { return Money(cents * count); }
    long long value() const { return cents; }
};

template<class T>
class sorted_set {
    std::vector<T> data;
public:
    bool insert(const T &x) {
        auto it = std::lower_bound(data.begin(), data.end(), x);
        if (it != data.end() && !(x < *it)) return false;
        data.insert(it, x);
        return true;
    }
    bool erase(const T &x) {
        auto it = std::lower_bound(data.begin(), data.end(), x);
        if (it == data.end() || x < *it) return false;
        data.erase(it);
        return true;
    }
    bool contains(const T &x) const {
        return std::binary_search(data.begin(), data.end(), x);
    }
    const std::vector<T>& values() const { return data; }
};

void testSet() {
    sorted_set<int> s;
    assert(!s.erase(42));
    assert(s.insert(5) && !s.insert(5));
    assert(s.insert(7) && s.insert(-3));
    assert(s.values() == std::vector<int>({-3, 5, 7}));
    assert(s.erase(5) && !s.contains(5));

    std::mt19937 engine(2026);
    std::set<int> reference{-3, 7};
    for (int i = 0; i < 1000; ++i) {
        int x = int(engine() % 101) - 50;
        if (engine() % 2)
            assert(s.insert(x) == reference.insert(x).second);
        else
            assert(s.erase(x) == (reference.erase(x) == 1));
        assert(s.contains(x) == (reference.count(x) == 1));
        assert(std::equal(s.values().begin(), s.values().end(),
                          reference.begin(), reference.end()));
    }
}

int main() {
    int a = 4, b = 7;
    std::cout << "max = " << basic::max(a,b) << ", min = " << basic::min(a,b);
    basic::swap(a,b);
    std::cout << ", swapped = " << a << ' ' << b << ", 4! = " << basic::factorial(4) << '\n';
    int n = 10;
    byValue(n);
    std::cout << "value: " << n;
    byReference(n);
    std::cout << ", reference: " << n;
    byPointer(&n);
    std::cout << ", pointer: " << n << '\n';
    std::cout << "initializer_list: ";
    print_func({2, 3, 5, 7});
    for (int i = 0; i <= 20; ++i)
        assert(basic::factorial(i) == generic::factorial<unsigned long long>(i));
    double x = 0.5, y = 2.5;
    generic::swap(x, y);
    assert(x == 2.5 && generic::max(x,y) == x && generic::min(x,y) == y);
    std::cout << "recursive and iterative factorials (0..20): OK\n";
    Money cost = Money(250) * 3 + Money(180) - Money(100);
    assert(cost.value() == 830);
    std::cout << "250 * 3 + 180 - 100 = " << cost.value() << " cents\n";
    testSet();
    std::cout << "sorted_set: edge cases and 1000 checks against std::set passed\n";
}
