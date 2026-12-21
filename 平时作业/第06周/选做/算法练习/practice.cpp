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

// 第 06 周
// 14 最长公共前缀
namespace lc14 {
string longestCommonPrefix(const vector<string>& a) {
    if (a.empty())
        return "";
    string prefix = a.front();
    for (const string& s : a) {
        size_t n = 0;
        while (n < prefix.size() && n < s.size() && s[n] == prefix[n])
            ++n;
        prefix.resize(n);
    }
    return prefix;
}
void test() {
    assert(longestCommonPrefix({"flower", "flow", "flight"}) == "fl");
}
} // namespace lc14

// 28 首次匹配的位置
namespace lc28 {
int strStr(const string& s, const string& t) {
    for (size_t i = 0; i + t.size() <= s.size(); ++i)
        if (s.compare(i, t.size(), t) == 0)
            return int(i);
    return -1;
}
void test() {
    assert(strStr("sadbutsad", "sad") == 0 && strStr("abc", "x") == -1);
}
} // namespace lc28

// 125 验证回文串
namespace lc125 {
bool isPalindrome(const string& s) {
    string a;
    for (unsigned char c : s)
        if (isalnum(c))
            a += char(tolower(c));
    return equal(a.begin(), a.end(), a.rbegin());
}
void test() {
    assert(isPalindrome("A man, a plan, a canal: Panama") && !isPalindrome("race a car"));
}
} // namespace lc125

// 242 有效的字母异位词
namespace lc242 {
bool isAnagram(const string& s, const string& t) {
    int cnt[26]{};
    for (char c : s)
        ++cnt[c - 'a'];
    for (char c : t)
        if (--cnt[c - 'a'] < 0)
            return false;
    return s.size() == t.size();
}
void test() {
    assert(isAnagram("anagram", "nagaram") && !isAnagram("rat", "car"));
}
} // namespace lc242

// 344 原地反转字符数组
namespace lc344 {
void reverseString(vector<char>& s) {
    for (size_t i = 0; i < s.size() / 2; ++i)
        swap(s[i], s[s.size() - 1 - i]);
}
void test() {
    vector<char> s{'h', 'e', 'l', 'l', 'o'};
    reverseString(s);
    assert(string(s.begin(), s.end()) == "olleh");
}
} // namespace lc344

int main() {
    lc14::test();
    cout << "LC 14  PASS\n";
    lc28::test();
    cout << "LC 28  PASS\n";
    lc125::test();
    cout << "LC 125  PASS\n";
    lc242::test();
    cout << "LC 242  PASS\n";
    lc344::test();
    cout << "LC 344  PASS\n";
    cout << "Week 06   PASS (5/5)\n";
}
