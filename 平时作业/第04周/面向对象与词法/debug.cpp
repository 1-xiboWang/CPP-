#include <iostream>
int main() {
    int sum = 7, n = 2;
    double wrong = sum / n;
    double average = static_cast<double>(sum) / n;
    std::cout << "integer division: " << wrong << ", fixed: " << average << '\n';
}
