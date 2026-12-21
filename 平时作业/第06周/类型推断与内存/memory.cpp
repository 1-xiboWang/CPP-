#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

struct A { char c; int i; char d; };
struct B { char c; char d; int i; };

int main() {
    std::uint32_t x=0x12345678;
    std::cout << "sizeof char short int float double: " << sizeof(char)
              << ' ' << sizeof(short) << ' ' << sizeof(int) << ' '
              << sizeof(float) << ' ' << sizeof(double) << '\n';
    std::cout << "&x = 0x" << std::hex << reinterpret_cast<std::uintptr_t>(&x);
    auto bytes = reinterpret_cast<unsigned char*>(&x);
    std::cout << "\nbytes:";
    for (size_t i=0; i<sizeof x; ++i) std::cout << ' ' << int(bytes[i]);
    std::cout << (bytes[0]==0x78 ? " (little endian)" : " (other order)");
    bytes[0]=0xff;
    std::cout << "\nafter bytes[0]=ff: " << x << std::dec << '\n';
    std::cout << "struct A B: " << sizeof(A) << ' ' << sizeof(B) << '\n';
    std::cout << std::setprecision(17) << std::boolalpha << "0.1+0.2 = "
              << 0.1+0.2 << ", equals 0.3? " << (0.1+0.2 == 0.3) << '\n';
    std::uint64_t f=1;
    bool overflow=false;
    for (unsigned i=1; i<=35; ++i) {
        if (!overflow && f>std::numeric_limits<std::uint64_t>::max()/i) {
            std::cout << "first overflow: " << i << "!\n";
            overflow=true;
        }
        f *= i;
    }
    std::cout << "35! mod 2^64: " << f << '\n';
    auto nan = std::numeric_limits<double>::quiet_NaN();
    auto inf = std::numeric_limits<double>::infinity();
    std::cout << nan << " isNaN=" << std::isnan(nan)
              << ", " << inf << " isInf=" << std::isinf(inf) << '\n';
    double plain=0, kahan=0, lost=0;
    for (int i=0; i<100000; ++i) {
        plain += 0.1;
        double term = 0.1-lost;
        double next = kahan+term;
        lost = (next-kahan)-term;
        kahan = next;
    }
    std::cout << "plain sum: " << plain << "\nKahan: " << kahan << '\n';
}
