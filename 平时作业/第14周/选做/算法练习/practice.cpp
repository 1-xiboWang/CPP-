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

// 第 14 周
// 412 Fizz Buzz
namespace lc412 {
vector<string> fizzBuzz(int n) {
    vector<string> a;
    for (int i = 1; i <= n; ++i) {
        string s;
        if (i % 3 == 0)
            s += "Fizz";
        if (i % 5 == 0)
            s += "Buzz";
        a.push_back(s.empty() ? to_string(i) : s);
    }
    return a;
}
void test() {
    auto a = fizzBuzz(15);
    assert(a[0] == "1" && a[2] == "Fizz" && a[4] == "Buzz" && a[14] == "FizzBuzz");
}
} // namespace lc412

// 448 寻找数组中消失的数字
namespace lc448 {
vector<int> findDisappearedNumbers(vector<int> a) {
    for (int x : a) {
        int i = abs(x) - 1;
        a[i] = -abs(a[i]);
    }
    vector<int> r;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i] > 0)
            r.push_back(i + 1);
    return r;
}
void test() {
    assert(findDisappearedNumbers({4, 3, 2, 7, 8, 2, 3, 1}) == vector<int>({5, 6}));
}
} // namespace lc448

// 485 最大连续 1 的个数
namespace lc485 {
int findMaxConsecutiveOnes(const vector<int>& a) {
    int cur = 0, best = 0;
    for (int x : a) {
        cur = x ? cur + 1 : 0;
        best = max(best, cur);
    }
    return best;
}
void test() {
    assert(findMaxConsecutiveOnes({1, 1, 0, 1, 1, 1}) == 3);
}
} // namespace lc485

// 704 二分查找
namespace lc704 {
int search(const vector<int>& a, int t) {
    int l = 0, r = int(a.size()) - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t)
            return m;
        if (a[m] < t)
            l = m + 1;
        else
            r = m - 1;
    }
    return -1;
}
void test() {
    assert(search({-1, 0, 3, 5, 9, 12}, 9) == 4 && search({1, 4, 7}, 6) == -1);
}
} // namespace lc704

// 1480 一维数组的前缀和
namespace lc1480 {
vector<int> runningSum(vector<int> a) {
    for (size_t i = 1; i < a.size(); ++i)
        a[i] += a[i - 1];
    return a;
}
void test() {
    assert(runningSum({1, 2, 3, 4}) == vector<int>({1, 3, 6, 10}));
}
} // namespace lc1480

int main() {
    lc412::test();
    cout << "LC 412  PASS\n";
    lc448::test();
    cout << "LC 448  PASS\n";
    lc485::test();
    cout << "LC 485  PASS\n";
    lc704::test();
    cout << "LC 704  PASS\n";
    lc1480::test();
    cout << "LC 1480  PASS\n";
    cout << "Week 14   PASS (5/5)\n";
}
