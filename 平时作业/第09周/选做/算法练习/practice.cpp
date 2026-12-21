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
struct TreeNode {
    int val;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

// 第 09 周
// 94 二叉树中序遍历
namespace lc94 {
void visit(TreeNode* p, vector<int>& a) {
    if (!p)
        return;
    visit(p->left, a);
    a.push_back(p->val);
    visit(p->right, a);
}
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> a;
    visit(root, a);
    return a;
}
void test() {
    TreeNode l{1}, r{3}, p{2, &l, &r};
    assert(inorderTraversal(&p) == vector<int>({1, 2, 3}));
}
} // namespace lc94

// 100 相同的树
namespace lc100 {
bool isSameTree(TreeNode* a, TreeNode* b) {
    if (!a || !b)
        return a == b;
    return a->val == b->val && isSameTree(a->left, b->left) && isSameTree(a->right, b->right);
}
void test() {
    TreeNode a{1}, b{1};
    assert(isSameTree(&a, &b));
    b.val = 2;
    assert(!isSameTree(&a, &b));
}
} // namespace lc100

// 101 对称二叉树
namespace lc101 {
bool mirror(TreeNode* a, TreeNode* b) {
    if (!a || !b)
        return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}
bool isSymmetric(TreeNode* root) {
    return !root || mirror(root->left, root->right);
}
void test() {
    TreeNode l{2}, r{2}, p{1, &l, &r};
    assert(isSymmetric(&p));
    r.val = 3;
    assert(!isSymmetric(&p));
}
} // namespace lc101

// 104 二叉树最大深度
namespace lc104 {
int maxDepth(TreeNode* p) {
    return p ? 1 + max(maxDepth(p->left), maxDepth(p->right)) : 0;
}
void test() {
    TreeNode c{3}, b{2, &c}, a{1, &b};
    assert(maxDepth(&a) == 3 && maxDepth(nullptr) == 0);
}
} // namespace lc104

// 226 翻转二叉树
namespace lc226 {
TreeNode* invertTree(TreeNode* p) {
    if (p) {
        swap(p->left, p->right);
        invertTree(p->left);
        invertTree(p->right);
    }
    return p;
}
void test() {
    TreeNode l{2}, r{3}, p{1, &l, &r};
    assert(invertTree(&p) == &p && p.left == &r && p.right == &l);
}
} // namespace lc226

int main() {
    lc94::test();
    cout << "LC 94  PASS\n";
    lc100::test();
    cout << "LC 100  PASS\n";
    lc101::test();
    cout << "LC 101  PASS\n";
    lc104::test();
    cout << "LC 104  PASS\n";
    lc226::test();
    cout << "LC 226  PASS\n";
    cout << "Week 09   PASS (5/5)\n";
}
