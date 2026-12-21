#include <algorithm>
#include <cassert>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifdef NDEBUG
#error "Enable assertions for these examples."
#endif
using namespace std;

// 第 11 周
// 191 二进制中 1 的个数
namespace lc191 {
int hammingWeight(uint32_t n) {
    int k = 0;
    while (n) {
        n &= n - 1;
        ++k;
    }
    return k;
}
void test() {
    assert(hammingWeight(11) == 3 && hammingWeight(0) == 0);
}
} // namespace lc191

// 231 判断 2 的幂
namespace lc231 {
bool isPowerOfTwo(int n) {
    return n > 0 && !(n & (n - 1));
}
void test() {
    assert(isPowerOfTwo(16) && !isPowerOfTwo(3) && !isPowerOfTwo(0));
}
} // namespace lc231

// 338 比特位计数
namespace lc338 {
vector<int> countBits(int n) {
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = a[i / 2] + (i & 1);
    return a;
}
void test() {
    assert(countBits(5) == vector<int>({0, 1, 1, 2, 1, 2}));
}
} // namespace lc338

// 461 汉明距离
namespace lc461 {
int hammingDistance(int x, int y) {
    int k = 0;
    for (unsigned n = x ^ y; n; n >>= 1)
        k += n & 1;
    return k;
}
void test() {
    assert(hammingDistance(1, 4) == 2);
}
} // namespace lc461

// 190 颠倒二进制位
namespace lc190 {
uint32_t reverseBits(uint32_t x) {
    uint32_t r = 0;
    for (int i = 0; i < 32; ++i) {
        r = (r << 1) | (x & 1);
        x >>= 1;
    }
    return r;
}
void test() {
    assert(reverseBits(43261596u) == 964176192u);
}
} // namespace lc190

int main() {
    lc191::test();
    cout << "LC 191  PASS\n";
    lc231::test();
    cout << "LC 231  PASS\n";
    lc338::test();
    cout << "LC 338  PASS\n";
    lc461::test();
    cout << "LC 461  PASS\n";
    lc190::test();
    cout << "LC 190  PASS\n";
    cout << "Week 11   PASS (5/5)\n";
}
