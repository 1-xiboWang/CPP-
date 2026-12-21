#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

struct Point { int x, y; };
struct Rect { int x, y, width, height; };

bool contains(Rect r, Point p) {
    return p.x >= r.x && p.x < 1LL*r.x + r.width &&
           p.y >= r.y && p.y < 1LL*r.y + r.height;
}

// 找到最后一个有效像素，空选区没有这个像素。
std::optional<Point> lastPixel(Rect r) {
    if (r.width <= 0 || r.height <= 0) return std::nullopt;
    return Point{r.x + (r.width-1), r.y + (r.height-1)};
}

// 不只检查一点，要求一个非空选区整体落在另一个选区内。
bool fits(Rect outer, Rect inner) {
    auto last = lastPixel(inner);
    return last && contains(outer, {inner.x,inner.y}) && contains(outer,*last);
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    bool fitsExactly = fits(r,{12,21,2,2});
    check(13, fitsExactly, fitsExactly && !fits(r,{12,21,3,2}) && !fits(r,{10,20,0,0}));
}
