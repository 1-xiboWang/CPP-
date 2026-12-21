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

// 第 12 周
// 283 移动零
namespace lc283 {
void moveZeroes(vector<int>& a) {
    size_t k = 0;
    for (int x : a)
        if (x)
            a[k++] = x;
    while (k < a.size())
        a[k++] = 0;
}
void test() {
    vector<int> a{0, 1, 0, 3, 12};
    moveZeroes(a);
    assert(a == vector<int>({1, 3, 12, 0, 0}));
}
} // namespace lc283

// 345 反转字符串中的元音
namespace lc345 {
string reverseVowels(string s) {
    const string vowels = "aeiouAEIOU";
    int l = 0, r = int(s.size()) - 1;
    while (l < r) {
        if (vowels.find(s[l]) == string::npos)
            ++l;
        else if (vowels.find(s[r]) == string::npos)
            --r;
        else
            swap(s[l++], s[r--]);
    }
    return s;
}
void test() {
    assert(reverseVowels("hello") == "holle");
}
} // namespace lc345

// 392 判断子序列
namespace lc392 {
bool isSubsequence(string s, string t) {
    size_t i = 0;
    for (char c : t)
        if (i < s.size() && s[i] == c)
            ++i;
    return i == s.size();
}
void test() {
    assert(isSubsequence("abc", "ahbgdc") && !isSubsequence("axc", "ahbgdc"));
}
} // namespace lc392

// 977 有序数组的平方
namespace lc977 {
vector<int> sortedSquares(const vector<int>& a) {
    int l = 0, r = int(a.size()) - 1;
    vector<int> b(a.size());
    for (int k = r; k >= 0; --k) {
        int x = abs(a[l]) > abs(a[r]) ? a[l++] : a[r--];
        b[k] = x * x;
    }
    return b;
}
void test() {
    assert(sortedSquares({-4, -1, 0, 3, 10}) == vector<int>({0, 1, 9, 16, 100}));
}
} // namespace lc977

// 1672 最富有客户的资产总量
namespace lc1672 {
int maximumWealth(const vector<vector<int>>& a) {
    int best = 0;
    for (const auto& row : a)
        best = max(best, accumulate(row.begin(), row.end(), 0));
    return best;
}
void test() {
    assert(maximumWealth({{1, 2, 3}, {3, 4, 2}}) == 9);
}
} // namespace lc1672

int main() {
    lc283::test();
    cout << "LC 283  PASS\n";
    lc345::test();
    cout << "LC 345  PASS\n";
    lc392::test();
    cout << "LC 392  PASS\n";
    lc977::test();
    cout << "LC 977  PASS\n";
    lc1672::test();
    cout << "LC 1672  PASS\n";
    cout << "Week 12   PASS (5/5)\n";
}
