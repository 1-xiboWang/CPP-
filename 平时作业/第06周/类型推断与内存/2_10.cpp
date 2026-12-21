#include <iostream>
#include <utility>
using Counts = std::pair<int,int>;

template<class T>
Counts countSigns(std::istream& in) {
    Counts result{};
    T x;
    while (in >> x && x != 0) {
        if (x > 0) ++result.first;
        else ++result.second;
    }
    return result;
}
int main() {
    auto [positive, negative] = countSigns<int>(std::cin);
    std::cout << positive << ' ' << negative << '\n';
}
