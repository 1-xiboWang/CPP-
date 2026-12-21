#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Point { int x, y; };

// 从两个向量的叉积扩展到三个点围出的三角形面积。
double triangle(Point a, Point b, Point c) {
    double x1 = double(b.x) - a.x, y1 = double(b.y) - a.y;
    double x2 = double(c.x) - a.x, y2 = double(c.y) - a.y;
    return std::abs(x1*y2 - y1*x2) / 2.0;
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    auto area = triangle({1,1},{4,1},{1,5});
    check(5, area, area == 6 && triangle({0,0},{1,1},{2,2}) == 0);
}
