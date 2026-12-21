#include <chrono>
#include <iomanip>
#include <iostream>

// 强制保留一次实际调用，作为对照。其余版本由编译器自行优化。
using U64 = unsigned long long;
__attribute__((noinline)) U64 ordinary(U64 x, U64 y) { return x + y; }
inline U64 inlined(U64 x, U64 y) { return x + y; }
#define ADD(x, y) ((x) + (y))
constexpr U64 constantAdd(U64 x, U64 y) { return x + y; }

struct Add {
    inline U64 operator()(U64 x, U64 y) const { return x + y; }
};

template<class F> bool measure(const char *name, F add) {
    constexpr U64 n = 100000000;
    // 各组都逐步写回，防止整个累加循环被替换成闭式公式。
    volatile U64 total = 0;
    auto begin = std::chrono::steady_clock::now();
    for (U64 i = 1; i <= n; ++i) total = add(total, i);
    auto end = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - begin).count();
    std::cout << std::setw(12) << name << "  sum = " << total << "  "
              << std::fixed << std::setprecision(3) << ms << " ms\n";
    return total == n * (n + 1) / 2;
}

int main() {
    std::cout << "Sum from 1 to 100000000\n";
    bool ok = measure("noinline", [](U64 x, U64 y){ return ordinary(x,y); });
    ok &= measure("inline", [](U64 x, U64 y){ return inlined(x,y); });
    ok &= measure("macro", [](U64 x, U64 y){ return ADD(x,y); });
    ok &= measure("constexpr", [](U64 x, U64 y){ return constantAdd(x,y); });
    ok &= measure("functor", Add{});
    return !ok;
}
