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

// 第 05 周
// 121 买卖股票的最佳时机
namespace lc121 {
int maxProfit(const vector<int>& prices) {
    int low = INT_MAX, best = 0;
    for (int p : prices) {
        low = min(low, p);
        best = max(best, p - low);
    }
    return best;
}
void test() {
    assert(maxProfit({7, 1, 5, 3, 6, 4}) == 5 && maxProfit({3, 2, 1}) == 0);
}
} // namespace lc121

// 136 只出现一次的数字
namespace lc136 {
int singleNumber(const vector<int>& a) {
    int ans = 0;
    for (int x : a)
        ans ^= x;
    return ans;
}
void test() {
    assert(singleNumber({4, 1, 2, 1, 2}) == 4);
}
} // namespace lc136

// 169 多数元素
namespace lc169 {
int majorityElement(const vector<int>& a) {
    int candidate = 0, votes = 0;
    for (int x : a) {
        if (!votes)
            candidate = x;
        votes += (x == candidate ? 1 : -1);
    }
    return candidate;
}
void test() {
    assert(majorityElement({2, 2, 1, 1, 1, 2, 2}) == 2);
}
} // namespace lc169

// 217 存在重复元素
namespace lc217 {
bool containsDuplicate(const vector<int>& a) {
    unordered_set<int> seen;
    for (int x : a)
        if (!seen.insert(x).second)
            return true;
    return false;
}
void test() {
    assert(containsDuplicate({1, 2, 3, 1}) && !containsDuplicate({1, 2, 3}));
}
} // namespace lc217

// 268 丢失的数字
namespace lc268 {
int missingNumber(const vector<int>& a) {
    int ans = a.size();
    for (int i = 0; i < int(a.size()); ++i)
        ans ^= i ^ a[i];
    return ans;
}
void test() {
    assert(missingNumber({3, 0, 1}) == 2 && missingNumber({0, 1}) == 2);
}
} // namespace lc268

int main() {
    lc121::test();
    cout << "LC 121  PASS\n";
    lc136::test();
    cout << "LC 136  PASS\n";
    lc169::test();
    cout << "LC 169  PASS\n";
    lc217::test();
    cout << "LC 217  PASS\n";
    lc268::test();
    cout << "LC 268  PASS\n";
    cout << "Week 05   PASS (5/5)\n";
}
