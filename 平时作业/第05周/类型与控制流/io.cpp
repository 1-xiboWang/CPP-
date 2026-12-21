#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int main() {
    int a, b, c;
    std::cout << "Three integers: ";
    if (!(std::cin >> a >> b >> c)) {
        std::cerr << "Invalid integer input.\n";
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string name, line;
    std::cout << "Name: ";
    if (!std::getline(std::cin, name) || name.empty()) {
        std::cerr << "Missing name.\n";
        return 1;
    }
    double mean = (double(a) + b + c) / 3;
    std::cout << "Welcome, " << name << "! Mean = " << mean << '\n';
    for (int i = 1; i <= 9; ++i) {
        for (int j = 1; j <= i; ++j)
            std::cout << j << '*' << i << '=' << std::setw(2) << i*j << "  ";
        std::cout << '\n';
    }
    std::cout << std::showbase << std::hex << a << "  " << std::oct << a << std::dec
              << "\nPrice = " << std::fixed << std::setprecision(2) << 19.9
              << "\n3 significant digits = " << std::defaultfloat
              << std::setprecision(3) << 3.1415926 << '\n';
    std::cout << "CSV (no quoted commas): ";
    if (std::getline(std::cin, line)) {
        std::istringstream row(line);
        std::string cell;
        while (std::getline(row, cell, ',')) std::cout << '[' << cell << ']';
        if (!line.empty() && line.back() == ',') std::cout << "[]";
        std::cout << '\n';
    }
    std::ofstream log("average.log", std::ios::app);
    if (!(log << a << ',' << b << ',' << c << ",average=" << mean << '\n')) {
        std::cerr << "Log write failed.\n";
        return 1;
    }
}
