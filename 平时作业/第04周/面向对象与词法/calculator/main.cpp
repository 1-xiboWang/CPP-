#include "calculator.hpp"
#include <iomanip>
#include <iostream>

void showHistory(const Calculator& calc) {
    if (calc.history().empty()) {
        std::cout << "No calculations yet.\n";
        return;
    }
    for (const auto& entry : calc.history()) {
        std::cout << entry.formula << " = " << entry.result << '\n';
    }
}

int main() {
    Calculator calc;
    std::cout << std::setprecision(12)
              << "Calculator | + - * / ( ) | ans history clear quit\n";
    std::string line;
    while (std::getline(std::cin,line)) {
        if (line.empty()) continue;
        if (line == "quit") break;
        if (line == "history") {
            showHistory(calc);
            continue;
        }
        if (line == "clear") {
            calc.clear();
            std::cout << "History cleared.\n";
            continue;
        }
        try {
            double result = calc.calculate(line);
            std::cout << line << " = " << result << '\n';
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}
