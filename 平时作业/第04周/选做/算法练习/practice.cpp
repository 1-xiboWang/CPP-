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

// 第 04 周
// 1 两数之和
namespace lc1 {
vector<int> twoSum(const vector<int>& a, int target) {
    unordered_map<long long, int> seen;
    for (int i = 0; i < int(a.size()); ++i) {
        auto it = seen.find(1LL * target - a[i]);
        if (it != seen.end())
            return {it->second, i};
        seen[a[i]] = i;
    }
    return {};
}
void test() {
    assert(twoSum({2, 7, 11, 15}, 9) == vector<int>({0, 1}));
}
} // namespace lc1

// 26 有序数组去重
namespace lc26 {
int removeDuplicates(vector<int>& a) {
    int k = 0;
    for (int x : a)
        if (k == 0 || a[k - 1] != x)
            a[k++] = x;
    return k;
}
void test() {
    vector<int> a{1, 1, 2};
    assert(removeDuplicates(a) == 2 && a[0] == 1 && a[1] == 2);
}
} // namespace lc26

// 27 移除指定元素
namespace lc27 {
int removeElement(vector<int>& a, int v) {
    int k = 0;
    for (int x : a)
        if (x != v)
            a[k++] = x;
    return k;
}
void test() {
    vector<int> a{3, 2, 2, 3};
    assert(removeElement(a, 3) == 2 && a[0] == 2 && a[1] == 2);
}
} // namespace lc27

// 35 搜索插入位置
namespace lc35 {
int searchInsert(const vector<int>& a, int t) {
    int l = 0, r = a.size();
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < t)
            l = m + 1;
        else
            r = m;
    }
    return l;
}
void test() {
    assert(searchInsert({1, 3, 5, 6}, 2) == 1 && searchInsert({1, 3, 5, 6}, 5) == 2);
}
} // namespace lc35

// 88 合并两个有序数组
namespace lc88 {
void merge(vector<int>& a, int m, const vector<int>& b, int n) {
    int k = m + n;
    while (n) {
        if (m && a[m - 1] > b[n - 1])
            a[--k] = a[--m];
        else
            a[--k] = b[--n];
    }
}
void test() {
    vector<int> a{1, 2, 3, 0, 0, 0};
    merge(a, 3, {2, 5, 6}, 3);
    assert(a == vector<int>({1, 2, 2, 3, 5, 6}));
}
} // namespace lc88

int main() {
    lc1::test();
    cout << "LC 1  PASS\n";
    lc26::test();
    cout << "LC 26  PASS\n";
    lc27::test();
    cout << "LC 27  PASS\n";
    lc35::test();
    cout << "LC 35  PASS\n";
    lc88::test();
    cout << "LC 88  PASS\n";
    cout << "Week 04   PASS (5/5)\n";
}
