#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Point { int x, y; };

// 先提升类型再相乘。这里假定坐标绝对值不超过 10 亿。
long long wideDot(Point a, Point b) {
    return 1LL * a.x * b.x + 1LL * a.y * b.y;
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    auto dot = wideDot({50000,50000},{50000,50000});
    check(3, dot, dot == 5000000000LL && wideDot({1,1},{1,-1}) == 0);
}
