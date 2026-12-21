#include <iostream>
#include <vector>

int main() {
    int n;
    if (!(std::cin >> n) || n < 0 || n > 10000) return 1;
    // 低位在前。每次乘一个整数后，从个位起向前进位。
    std::vector<int> digits{1};
    for (int i = 2; i <= n; ++i) {
        int carry = 0;
        for (int &d : digits) {
            int t = d * i + carry;
            d = t % 10;
            carry = t / 10;
        }
        while (carry) {
            digits.push_back(carry % 10);
            carry /= 10;
        }
    }
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) std::cout << *it;
    std::cout << '\n';
}
