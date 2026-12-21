#include <iostream>
#include <stdexcept>
namespace generic {
template<class T> T factorial(int n) {
    if (n < 0 || n > 20) throw std::out_of_range("factorial");
    T product = 1;
    for (int i = 2; i <= n; ++i) product *= i;
    return product;
}
}
int main(){std::cout << generic::factorial<unsigned long long>(4) << std::endl;}
