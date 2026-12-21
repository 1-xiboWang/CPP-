#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Rect { int x, y, width, height; };

// 增加最小边长限制，排除过小的缩略图。
bool largeEnough(Rect r, int minSide) {
    return minSide > 0 && r.width >= minSide && r.height >= minSide;
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    bool usable = largeEnough(r,3);
    check(12, usable, usable && !largeEnough(r,4) && !largeEnough(r,0));
}
