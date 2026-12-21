#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Point3 { double x, y, z; };

// 从到原点的长度扩展到任意两点间的距离。
double distance3(Point3 a, Point3 b) {
    return std::hypot(a.x-b.x, a.y-b.y, a.z-b.z);
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    auto dist = distance3({1,2,3},{3,5,9});
    check(7, dist, dist == 7 && distance3({1,2,3},{1,2,3}) == 0);
}
