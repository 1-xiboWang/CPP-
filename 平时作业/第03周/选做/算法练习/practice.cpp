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

// 第 03 周
// 9 回文数
namespace lc9 {
bool isPalindrome(int x) {
    if (x < 0 || (x && x % 10 == 0))
        return false;
    int r = 0;
    while (x > r) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return x == r || x == r / 10;
}
void test() {
    assert(isPalindrome(121) && !isPalindrome(-121) && !isPalindrome(10));
}
} // namespace lc9

// 13 罗马数字转整数
namespace lc13 {
int romanToInt(string s) {
    const unordered_map<char, int> val{{'I', 1},   {'V', 5},   {'X', 10},  {'L', 50},
                                       {'C', 100}, {'D', 500}, {'M', 1000}};
    int result = 0, prev = 0;
    for (auto i = s.rbegin(); i != s.rend(); ++i) {
        int x = val.at(*i);
        result += x < prev ? -x : x;
        prev = x;
    }
    return result;
}
void test() {
    assert(romanToInt("MCMXCIV") == 1994 && romanToInt("III") == 3);
}
} // namespace lc13

// 58 最后一个单词的长度
namespace lc58 {
int lengthOfLastWord(string s) {
    int n = s.size();
    while (n && s[n - 1] == ' ')
        --n;
    int end = n;
    while (n && s[n - 1] != ' ')
        --n;
    return end - n;
}
void test() {
    assert(lengthOfLastWord("Hello World  ") == 5);
}
} // namespace lc58

// 66 数组形式的整数加一
namespace lc66 {
vector<int> plusOne(vector<int> a) {
    for (int i = int(a.size()) - 1; i >= 0; --i) {
        if (++a[i] < 10)
            return a;
        a[i] = 0;
    }
    a.insert(a.begin(), 1);
    return a;
}
void test() {
    assert(plusOne({9, 9}) == vector<int>({1, 0, 0}));
}
} // namespace lc66

// 69 整数平方根
namespace lc69 {
int mySqrt(int x) {
    int l = 0, r = x;
    while (l < r) {
        int m = l + (r - l) / 2 + 1;
        if (m <= x / m)
            l = m;
        else
            r = m - 1;
    }
    return l;
}
void test() {
    assert(mySqrt(8) == 2 && mySqrt(0) == 0 && mySqrt(INT_MAX) == 46340);
}
} // namespace lc69

int main() {
    lc9::test();
    cout << "LC 9  PASS\n";
    lc13::test();
    cout << "LC 13  PASS\n";
    lc58::test();
    cout << "LC 58  PASS\n";
    lc66::test();
    cout << "LC 66  PASS\n";
    lc69::test();
    cout << "LC 69  PASS\n";
    cout << "Week 03   PASS (5/5)\n";
}
