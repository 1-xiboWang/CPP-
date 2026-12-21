#include "inline_math.hpp"
#include <cassert>
#include <iostream>

// 固定外层函数的符号名，方便对比内部调用。
extern "C" int probe(int x) { return arithmetic::twice(x) + 1; }

int main() {
    using namespace arithmetic;
    assert(otherAddress() == &twice);
    std::cout << "two translation units, same inline function address: yes\n";
    std::cout << "max(12,18) = " << max(12,18) << ", min = " << min(12,18)
              << ", gcd = " << gcd(12,18) << ", probe(6) = " << probe(6) << '\n';
}
