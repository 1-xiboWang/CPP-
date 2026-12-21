#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Point { int x, y; };
struct Rect { int x, y, width, height; };

bool contains(Rect r, Point p) {
    return p.x >= r.x && p.x < 1LL*r.x + r.width &&
           p.y >= r.y && p.y < 1LL*r.y + r.height;
}

// 从判断一个点改为统计一批点。
int countInside(Rect r, const std::vector<Point> &points) {
    int count = 0;
    for (Point p : points)
        if (contains(r, p)) ++count;
    return count;
}

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    Rect r{10,20,4,3};
    int count = countInside(r, {{10,20},{13,22},{14,20},{10,23}});
    check(6, count, count == 2 && countInside(r,{}) == 0);
}
