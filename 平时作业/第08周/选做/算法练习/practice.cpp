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
struct ListNode {
    int val;
    ListNode* next = nullptr;
};

// 第 08 周
// 21 合并有序链表
namespace lc21 {
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode h{0};
    auto tail = &h;
    while (a && b) {
        auto& p = (a->val < b->val ? a : b);
        tail->next = p;
        tail = p;
        p = p->next;
    }
    tail->next = a ? a : b;
    return h.next;
}
void test() {
    ListNode c{3}, a{1, &c}, b{2};
    assert(mergeTwoLists(&a, &b) == &a && a.next == &b && b.next == &c);
}
} // namespace lc21

// 83 删除有序链表中的重复值
namespace lc83 {
ListNode* deleteDuplicates(ListNode* h) {
    auto p = h;
    while (p && p->next) {
        if (p->val == p->next->val)
            p->next = p->next->next;
        else
            p = p->next;
    }
    return h;
}
void test() {
    ListNode c{2}, b{1, &c}, a{1, &b};
    assert(deleteDuplicates(&a) == &a && a.next == &c);
}
} // namespace lc83

// 141 环形链表
namespace lc141 {
bool hasCycle(ListNode* h) {
    auto slow = h, fast = h;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
            return true;
    }
    return false;
}
void test() {
    ListNode b{2}, a{1, &b};
    assert(!hasCycle(&a));
    b.next = &a;
    assert(hasCycle(&a));
}
} // namespace lc141

// 206 反转链表
namespace lc206 {
ListNode* reverseList(ListNode* h) {
    ListNode* prev = nullptr;
    while (h) {
        auto n = h->next;
        h->next = prev;
        prev = h;
        h = n;
    }
    return prev;
}
void test() {
    ListNode b{2}, a{1, &b};
    assert(reverseList(&a) == &b && b.next == &a && !a.next);
}
} // namespace lc206

// 876 链表中点
namespace lc876 {
ListNode* middleNode(ListNode* h) {
    auto fast = h;
    while (fast && fast->next) {
        h = h->next;
        fast = fast->next->next;
    }
    return h;
}
void test() {
    ListNode c{3}, b{2, &c}, a{1, &b};
    assert(middleNode(&a) == &b && middleNode(&b) == &c);
}
} // namespace lc876

int main() {
    lc21::test();
    cout << "LC 21  PASS\n";
    lc83::test();
    cout << "LC 83  PASS\n";
    lc141::test();
    cout << "LC 141  PASS\n";
    lc206::test();
    cout << "LC 206  PASS\n";
    lc876::test();
    cout << "LC 876  PASS\n";
    cout << "Week 08   PASS (5/5)\n";
}
