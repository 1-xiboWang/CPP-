#include <algorithm>
#include <iostream>
#include <random>
#include <string>

bool leap(int y) { return y%400 == 0 || (y%4 == 0 && y%100 != 0); }
int dayOfYear(int y, int m, int d) {
    int days[] = {0,31,28+leap(y),31,30,31,30,31,31,30,31,30,31};
    if (y < 1 || m < 1 || m > 12 || d < 1 || d > days[m]) return -1;
    for (int i = 1; i < m; ++i) d += days[i];
    return d;
}
bool prime(int n) {
    for (int i = 2; i*i <= n; ++i)
        if (n%i == 0) return false;
    return n >= 2;
}
void guess() {
    std::mt19937 rng(std::random_device{}());
    int target = std::uniform_int_distribution<int>(1, 100)(rng);
    std::cout << "Guess 1..100\n";
    for (int x; std::cin >> x;) {
        if (x == target) { std::cout << "Right!\n"; break; }
        std::cout << (x < target ? "Too small\n" : "Too large\n");
    }
}
int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "guess") {
        guess();
        return 0;
    }
    // 输入 n、年、月、日、待判回文的整数，后续整数求和至 EOF。
    int n, y, m, d;
    long long number;
    if (!(std::cin >> n >> y >> m >> d >> number) || n < 0 || n > 10000000) {
        std::cerr << "Expected: n (0..10000000) year month day number\n";
        return 1;
    }
    long long a=0, b=0, c=0;
    for (int i=1; i<=n; ++i) a += i;
    int i=1;
    while (i<=n) b += i++;
    i=1;
    if (n>0) {
        do { c += i++; } while (i<=n);
    }
    std::cout << "sums: " << a << ' ' << b << ' ' << c << '\n';
    int day = dayOfYear(y,m,d);
    if (day < 0) std::cout << "invalid date\n";
    else std::cout << (leap(y) ? "leap" : "common") << " year, day " << day << '\n';
    std::cout << "primes:";
    for (int v=1; v<=100; ++v) if (prime(v)) std::cout << ' ' << v;
    std::cout << "\nFibonacci:";
    for (int j=0, x=1, z=1; j<30; ++j) {
        std::cout << ' ' << x;
        int next = x+z;
        x=z;
        z=next;
    }
    std::cout << "\nroosters hens chicks\n";
    for (int r=0; r<=20; ++r) {
        for (int h=0; h<=33; ++h) {
            int chicks = 100-r-h;
            if (chicks%3 == 0 && 5*r + 3*h + chicks/3 == 100)
                std::cout << r << ' ' << h << ' ' << chicks << '\n';
        }
    }
    std::string s=std::to_string(number);
    std::cout << "palindrome: " << std::boolalpha
              << std::equal(s.begin(), s.end(), s.rbegin()) << '\n';
    long long sum=0;
    int v;
    while (std::cin >> v) sum += v;
    std::cout << "EOF sum: " << sum << '\n';
}
