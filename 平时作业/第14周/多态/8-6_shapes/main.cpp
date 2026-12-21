#include <iomanip>
#include <iostream>
#include <stdexcept>
class Shape {
public:
    virtual double getArea() const = 0;
    virtual double getPerim() const = 0;
    virtual ~Shape() = default;
};
class Rectangle : public Shape {
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {
        if (w < 0 || h < 0)
            throw std::invalid_argument("negative size");
    }
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2 * (width + height); }
};
class Circle : public Shape {
    double radius;
    static constexpr double pi = 3.14159265358979323846;

public:
    explicit Circle(double r) : radius(r) {
        if (r < 0)
            throw std::invalid_argument("negative radius");
    }
    double getArea() const override { return pi * radius * radius; }
    double getPerim() const override { return 2 * pi * radius; }
};
int main() {
    double w, h, r;
    if (!(std::cin >> w >> h >> r))
        return 1;
    try {
        Rectangle rectangle(w, h);
        Circle circle(r);
        const Shape* objects[] = {&rectangle, &circle};
        const char* names[] = {"Rectangle", "Circle"};
        std::cout << std::fixed << std::setprecision(4);
        for (int i = 0; i < 2; ++i)
            std::cout << names[i] << " area=" << objects[i]->getArea()
                      << " perimeter=" << objects[i]->getPerim() << '\n';
    } catch (const std::invalid_argument& e) {
        std::cout << "invalid: " << e.what() << '\n';
    }
}
