#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

struct Point { int x, y; };
struct Rect { int x, y, width, height; };

bool contains(Rect r, Point p) {
    return p.x >= r.x && p.x < 1LL*r.x + r.width &&
           p.y >= r.y && p.y < 1LL*r.y + r.height;
}

// 把图像中的点换算到选区自己的坐标系。
Point local(Rect r, Point p) {
    if (!contains(r,p)) throw std::out_of_range("outside");
    return {p.x - r.x, p.y - r.y};
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    auto p = local(r,{12,21});
    bool rejected = false;
    try { local(r,{14,21}); }
    catch (const std::out_of_range &) { rejected = true; }
    check(8, std::to_string(p.x)+","+std::to_string(p.y), p.x==2 && p.y==1 && rejected);
}
