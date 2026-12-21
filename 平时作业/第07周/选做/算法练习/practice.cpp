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

// 第 07 周
// 20 有效括号
namespace lc20 {
bool isValid(string s) {
    string a;
    for (char c : s) {
        if (c == '(')
            a += ')';
        else if (c == '[')
            a += ']';
        else if (c == '{')
            a += '}';
        else {
            if (a.empty() || a.back() != c)
                return false;
            a.pop_back();
        }
    }
    return a.empty();
}
void test() {
    assert(isValid("([])") && !isValid("([)]"));
}
} // namespace lc20

// 225 用队列实现栈
namespace lc225 {
class MyStack {
    queue<int> q;

public:
    void push(int x) {
        int n = q.size();
        q.push(x);
        while (n--) {
            q.push(q.front());
            q.pop();
        }
    }
    int pop() {
        int x = top();
        q.pop();
        return x;
    }
    int top() { return q.front(); }
    bool empty() { return q.empty(); }
};
void test() {
    MyStack s;
    s.push(1);
    s.push(2);
    assert(s.top() == 2 && s.pop() == 2 && s.pop() == 1 && s.empty());
}
} // namespace lc225

// 232 用栈实现队列
namespace lc232 {
class MyQueue {
    stack<int> a, b;

public:
    void push(int x) { a.push(x); }
    int peek() {
        if (b.empty())
            while (!a.empty()) {
                b.push(a.top());
                a.pop();
            }
        return b.top();
    }
    int pop() {
        int x = peek();
        b.pop();
        return x;
    }
    bool empty() { return a.empty() && b.empty(); }
};
void test() {
    MyQueue q;
    q.push(1);
    q.push(2);
    assert(q.peek() == 1 && q.pop() == 1 && !q.empty());
}
} // namespace lc232

// 682 棒球比赛计分
namespace lc682 {
int calPoints(vector<string> ops) {
    vector<int> a;
    for (auto& op : ops) {
        if (op == "C")
            a.pop_back();
        else if (op == "D")
            a.push_back(2 * a.back());
        else if (op == "+")
            a.push_back(a.back() + a[a.size() - 2]);
        else
            a.push_back(stoi(op));
    }
    return accumulate(a.begin(), a.end(), 0);
}
void test() {
    assert(calPoints({"5", "2", "C", "D", "+"}) == 30);
}
} // namespace lc682

// 1047 删除相邻重复字符
namespace lc1047 {
string removeDuplicates(string s) {
    string a;
    for (char c : s)
        if (!a.empty() && c == a.back())
            a.pop_back();
        else
            a += c;
    return a;
}
void test() {
    assert(removeDuplicates("abbaca") == "ca");
}
} // namespace lc1047

int main() {
    lc20::test();
    cout << "LC 20  PASS\n";
    lc225::test();
    cout << "LC 225  PASS\n";
    lc232::test();
    cout << "LC 232  PASS\n";
    lc682::test();
    cout << "LC 682  PASS\n";
    lc1047::test();
    cout << "LC 1047  PASS\n";
    cout << "Week 07   PASS (5/5)\n";
}
