#include <array>
#include <iomanip>
#include <iostream>

// C++11 版本只有一个 return，递归计算 1/d 的反正切。
// term 在第 k 层等于 (-1)^k * (1/d)^(2*k+1)。
constexpr double series(double term, double d, int k) {
    return k == 20 ? 0.0 : term / (2*k + 1) + series(-term / (d*d), d, k+1);
}
constexpr double my_pi() {
    return 16 * series(1.0/5, 5, 0) - 4 * series(1.0/239, 239, 0);
}
static_assert(my_pi() > 3.14159265358979 && my_pi() < 3.14159265358980, "pi");

#if __cplusplus >= 201402L
constexpr unsigned long long factorial(int n) {
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}
constexpr unsigned long long fib(int n) {
    unsigned long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        auto next = a + b;
        a = b;
        b = next;
    }
    return a;
}
static_assert(fib(10) == 55 && factorial(5) == 120, "loop test");
#endif

#if __cplusplus >= 201703L
template<std::size_t N>
constexpr std::array<int, N> insertionSort(std::array<int, N> a) {
    for (std::size_t i = 1; i < N; ++i) {
        int x = a[i];
        auto j = i;
        while (j && x < a[j-1]) {
            a[j] = a[j-1];
            --j;
        }
        a[j] = x;
    }
    return a;
}
constexpr auto sorted = insertionSort(std::array<int, 5>{7, 1, 4, 1, -2});
static_assert(sorted[0] == -2 && sorted[1] == 1 && sorted[2] == 1 &&
              sorted[3] == 4 && sorted[4] == 7, "sort test");
#endif

#if __cplusplus > 201703L
consteval int square(int x) { return x * x; }
static_assert(square(9) == 81, "consteval");
#endif

int main() {
    std::cout << "C++11 my_pi = " << std::setprecision(16) << my_pi() << '\n';
#if __cplusplus >= 201402L
    std::cout << "C++14 loop: 5! = " << factorial(5) << ", fib(10) = " << fib(10) << '\n';
#endif
#if __cplusplus >= 201703L
    std::cout << "C++17 array:";
    for (int x : sorted) std::cout << ' ' << x;
    std::cout << '\n';
#endif
#if __cplusplus > 201703L
    std::cout << "C++20 consteval: 9 squared = " << square(9) << '\n';
#endif
}
