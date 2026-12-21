#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

const std::map<std::string,double> atom = {
    {"C",12.011},{"H",1.008},{"O",15.999},{"N",14.007},{"Na",22.990},
    {"Cl",35.45},{"S",32.06},{"K",39.098},{"Mg",24.305},{"Ca",40.078}
};
#include <regex>

double mass(const std::string& s) {
    static const std::regex part("([A-Z][a-z]?)([1-9][0-9]*)?");
    double total=0;
    auto begin=s.begin();
    std::smatch match;
    while (begin!=s.end()) {
        if (!std::regex_search(begin,s.end(),match,part,std::regex_constants::match_continuous))
            throw std::invalid_argument("formula");
        auto n=match[2].matched ? std::stoul(match[2].str()) : 1;
        total += atom.at(match[1].str()) * n;
        begin=match[0].second;
    }
    return total;
}

int main() {
    std::string formula;
    while (std::cin >> formula) {
        try {
            double value = mass(formula);
            std::cout << formula << " = " << std::fixed << std::setprecision(2)
                      << value << " g/mol\n";
        } catch (const std::exception&) {
            std::cout << formula << ": invalid or unsupported formula\n";
        }
    }
}
