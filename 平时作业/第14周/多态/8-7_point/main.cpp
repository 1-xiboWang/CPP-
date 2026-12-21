#include <iostream>
class Point {
    int x, y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    Point& operator++() {
        ++x;
        ++y;
        return *this;
    }
    Point operator++(int) {
        Point old = *this;
        ++(*this);
        return old;
    }
    Point& operator--() {
        --x;
        --y;
        return *this;
    }
    Point operator--(int) {
        Point old = *this;
        --(*this);
        return old;
    }
    friend std::ostream& operator<<(std::ostream& out, const Point& p) {
        return out << '(' << p.x << ',' << p.y << ')';
    }
};
int main() {
    int x, y;
    if (!(std::cin >> x >> y))
        return 1;
    Point p(x, y);
    std::cout << "initial " << p << '\n';
    Point& prefix = ++p;
    std::cout << "++p result=" << prefix << " current=" << p
              << " same object=" << std::boolalpha << (&prefix == &p) << '\n';
    Point old = p++;
    std::cout << "p++ result=" << old << " current=" << p << '\n';
    Point& back = --p;
    std::cout << "--p result=" << back << " current=" << p << '\n';
    old = p--;
    std::cout << "p-- result=" << old << " current=" << p << '\n';
}
