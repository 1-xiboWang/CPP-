#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Rect { int x, y, width, height; };

// 用大整数保存有效的像素总数。
long long pixelCount(Rect r) {
    if (r.width <= 0 || r.height <= 0) return 0;
    return 1LL * r.width * r.height;
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    auto total = pixelCount({0,0,70000,70000});
    check(11, total, total == 4900000000LL && pixelCount({0,0,-1,3}) == 0);
}
