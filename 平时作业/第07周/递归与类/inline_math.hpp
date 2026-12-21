#ifndef INLINE_MATH_HPP
#define INLINE_MATH_HPP
namespace arithmetic {
inline int max(int x, int y) { return x > y ? x : y; }
inline int min(int x, int y) { return x < y ? x : y; }
// 本例输入都是非负整数。
inline int gcd(int x, int y) {
    while (y) {
        int r = x % y;
        x = y;
        y = r;
    }
    return x;
}
inline int twice(int x) { return 2 * x; }
using Operation = int (*)(int);
Operation otherAddress();
}
#endif
