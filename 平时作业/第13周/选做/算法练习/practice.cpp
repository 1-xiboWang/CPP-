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

// 第 13 周
// 202 快乐数
namespace lc202 {
bool isHappy(int n) {
    unordered_set<int> s;
    while (n != 1 && s.insert(n).second) {
        int sum = 0;
        while (n) {
            int d = n % 10;
            sum += d * d;
            n /= 10;
        }
        n = sum;
    }
    return n == 1;
}
void test() {
    assert(isHappy(19) && !isHappy(2));
}
} // namespace lc202

// 205 同构字符串
namespace lc205 {
bool isIsomorphic(string s, string t) {
    if (s.size() != t.size())
        return false;
    unordered_map<char, int> a, b;
    for (int i = 0; i < int(s.size()); ++i) {
        if (a[s[i]] != b[t[i]])
            return false;
        a[s[i]] = b[t[i]] = i + 1;
    }
    return true;
}
void test() {
    assert(isIsomorphic("egg", "add") && !isIsomorphic("ab", "aa"));
}
} // namespace lc205

// 290 单词规律
namespace lc290 {
bool wordPattern(string p, string s) {
    istringstream in(s);
    unordered_map<char, int> a;
    unordered_map<string, int> b;
    string w;
    int k = 0;
    for (char c : p) {
        if (!(in >> w) || a[c] != b[w])
            return false;
        a[c] = b[w] = ++k;
    }
    return !(in >> w);
}
void test() {
    assert(wordPattern("abba", "cat dog dog cat") && !wordPattern("ab", "dog dog"));
}
} // namespace lc290

// 349 两个数组的交集
namespace lc349 {
vector<int> intersection(vector<int> a, vector<int> b) {
    unordered_set<int> s(a.begin(), a.end());
    vector<int> r;
    for (int x : b)
        if (s.erase(x))
            r.push_back(x);
    return r;
}
void test() {
    assert(intersection({1, 2, 2, 1}, {2, 2}) == vector<int>({2}));
}
} // namespace lc349

// 383 赎金信
namespace lc383 {
bool canConstruct(string s, string magazine) {
    int count[26]{};
    for (char c : magazine)
        ++count[c - 'a'];
    for (char c : s)
        if (--count[c - 'a'] < 0)
            return false;
    return true;
}
void test() {
    assert(canConstruct("aa", "aab") && !canConstruct("aa", "ab"));
}
} // namespace lc383

int main() {
    lc202::test();
    cout << "LC 202  PASS\n";
    lc205::test();
    cout << "LC 205  PASS\n";
    lc290::test();
    cout << "LC 290  PASS\n";
    lc349::test();
    cout << "LC 349  PASS\n";
    lc383::test();
    cout << "LC 383  PASS\n";
    cout << "Week 13   PASS (5/5)\n";
}
