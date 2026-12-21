#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Rect { int x, y, width, height; };
struct Size { int width, height; };

// 顺时针旋转 90 度后，只计算外框的新尺寸。
Size rotatedSize(Rect r) {
    return {r.height, r.width};
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    auto s = rotatedSize(r);
    check(10, std::to_string(s.width)+"x"+std::to_string(s.height),
          s.width==3 && s.height==4 && rotatedSize({0,0,4,4}).height == 4);
}
