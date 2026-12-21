#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

class BigInteger {
    std::string digits;
    bool negative;
public:
    explicit BigInteger(std::string text) : negative(!text.empty() && text.front() == '-') {
        if (text.empty()) throw std::invalid_argument("bad integer");
        if (negative || text.front() == '+') text.erase(0, 1);
        if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos)
            throw std::invalid_argument("bad integer");
        auto pos = text.find_first_not_of('0');
        digits = pos == std::string::npos ? "0" : text.substr(pos);
        if (digits == "0") negative = false;
    }
    BigInteger operator+(const BigInteger& other) const {
        // 让 a 的绝对值较大，异号相加时只需做一次减法。
        const auto &a = digits, &b = other.digits;
        if (a.size() < b.size() || (a.size() == b.size() && a < b))
            return other + *this;
        std::string result;
        int carry = 0, sign = negative == other.negative ? 1 : -1;
        for (size_t i = 0; i < a.size(); ++i) {
            int v = a[a.size()-1-i] - '0' + carry;
            if (i < b.size()) v += sign * (b[b.size()-1-i] - '0');
            carry = v < 0 ? -1 : v / 10;
            result += char('0' + v - carry * 10);
        }
        if (carry) result += '1';
        if (negative) result += '-';
        std::reverse(result.begin(), result.end());
        return BigInteger(result);
    }
    friend std::ostream& operator<<(std::ostream& out, const BigInteger& value) {
        return out << (value.negative ? "-" : "") << value.digits;
    }
};

int main() {
    std::string a, b;
    try {
        while (std::cin >> a >> b)
            std::cout << BigInteger(a) + BigInteger(b) << '\n';
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
