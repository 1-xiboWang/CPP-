#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

struct Point { int x, y; };

// 先提升类型再相乘。这里假定坐标绝对值不超过 10 亿。
long long wideDot(Point a, Point b) {
    return 1LL * a.x * b.x + 1LL * a.y * b.y;
}

// 用点积计算夹角余弦，零向量没有方向。
std::optional<double> cosine(Point a, Point b) {
    double length = std::hypot(a.x, a.y) * std::hypot(b.x, b.y);
    if (length == 0) return std::nullopt;
    return std::clamp(wideDot(a, b) / length, -1.0, 1.0);
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    auto c = cosine({1,0},{0,1});
    check(4, c.value(), c == 0 && !cosine({0,0},{3,4}));
}
