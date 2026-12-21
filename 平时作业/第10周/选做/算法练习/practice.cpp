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

// 第 10 周
// 70 爬楼梯
namespace lc70 {
int climbStairs(int n) {
    int a = 1, b = 1;
    for (int i = 2; i <= n; ++i) {
        int c = a + b;
        a = b;
        b = c;
    }
    return b;
}
void test() {
    assert(climbStairs(5) == 8 && climbStairs(1) == 1);
}
} // namespace lc70

// 118 杨辉三角
namespace lc118 {
vector<vector<int>> generate(int n) {
    vector<vector<int>> a;
    for (int i = 0; i < n; ++i) {
        a.emplace_back(i + 1, 1);
        for (int j = 1; j < i; ++j)
            a[i][j] = a[i - 1][j - 1] + a[i - 1][j];
    }
    return a;
}
void test() {
    auto a = generate(5);
    assert(a.size() == 5 && a[4] == vector<int>({1, 4, 6, 4, 1}));
}
} // namespace lc118

// 119 杨辉三角指定行
namespace lc119 {
vector<int> getRow(int n) {
    vector<int> a(n + 1);
    a[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j > 0; --j)
            a[j] += a[j - 1];
    return a;
}
void test() {
    assert(getRow(3) == vector<int>({1, 3, 3, 1}));
}
} // namespace lc119

// 509 斐波那契数
namespace lc509 {
int fib(int n) {
    int a = 0, b = 1;
    while (n--) {
        int c = a + b;
        a = b;
        b = c;
    }
    return a;
}
void test() {
    assert(fib(0) == 0 && fib(10) == 55);
}
} // namespace lc509

// 746 爬楼梯的最小花费
namespace lc746 {
int minCostClimbingStairs(const vector<int>& cost) {
    int a = 0, b = 0;
    for (int c : cost) {
        int next = min(a, b) + c;
        a = b;
        b = next;
    }
    return min(a, b);
}
void test() {
    assert(minCostClimbingStairs({10, 15, 20}) == 15);
}
} // namespace lc746

int main() {
    lc70::test();
    cout << "LC 70  PASS\n";
    lc118::test();
    cout << "LC 118  PASS\n";
    lc119::test();
    cout << "LC 119  PASS\n";
    lc509::test();
    cout << "LC 509  PASS\n";
    lc746::test();
    cout << "LC 746  PASS\n";
    cout << "Week 10   PASS (5/5)\n";
}
