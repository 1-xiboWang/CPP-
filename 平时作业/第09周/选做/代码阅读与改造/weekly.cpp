#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

struct Point { int x, y; };
struct Rect { int x, y, width, height; };

// 找到最后一个有效像素，空选区没有这个像素。
std::optional<Point> lastPixel(Rect r) {
    if (r.width <= 0 || r.height <= 0) return std::nullopt;
    return Point{r.x + (r.width-1), r.y + (r.height-1)};
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    auto q = lastPixel(r).value();
    check(9, std::to_string(q.x)+","+std::to_string(q.y),
          q.x==13 && q.y==22 && !lastPixel({0,0,0,1}));
}
