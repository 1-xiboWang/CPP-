#include <cassert>
#include <iostream>
#include <vector>
using Number = unsigned long long;

Number plain(int n) {
    return n < 2 ? n : plain(n - 1) + plain(n - 2);
}

Number fib(int n, std::vector<Number> &memo) {
    if (n < 2) return n;
    if (memo[n] == 0) memo[n] = fib(n - 1, memo) + fib(n - 2, memo);
    return memo[n];
}

int main() {
    int n;
    if (!(std::cin >> n) || n < 0 || n > 93) return 1;
    std::vector<Number> memo(n + 1);
    Number answer = fib(n, memo);
    if (n <= 25) assert(answer == plain(n));
    std::cout << answer << '\n';
}
