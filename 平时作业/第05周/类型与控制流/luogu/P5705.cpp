#include <iostream>
#include <algorithm>
#include <string>
int main() {
    std::string number;
    if (std::cin >> number) {
        std::reverse(number.begin(),number.end());
        std::cout << number << '\n';
    }
}
