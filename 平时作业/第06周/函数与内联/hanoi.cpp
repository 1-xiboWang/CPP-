#include <iostream>

void hanoi(int n, char from, char spare, char to) {
    if (n == 0) return;
    hanoi(n - 1, from, to, spare);
    std::cout << n << ' ' << from << " -> " << to << '\n';
    hanoi(n - 1, spare, from, to);
}

int main() {
    int n;
    if (!(std::cin >> n) || n < 0 || n > 20) return 1;
    hanoi(n, 'A', 'B', 'C');
}
