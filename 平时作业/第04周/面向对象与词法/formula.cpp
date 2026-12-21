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

double mass(const std::string& s) {
    double total=0;
    for (size_t i=0; i<s.size();) {
        if (!std::isupper((unsigned char)s[i])) throw std::invalid_argument("atom");
        std::string symbol(1,s[i++]);
        if (i<s.size() && std::islower((unsigned char)s[i])) symbol += s[i++];
        auto start=i;
        while (i<s.size() && std::isdigit((unsigned char)s[i])) ++i;
        if (start<i && s[start]=='0') throw std::invalid_argument("count");
        auto n = i==start ? 1 : std::stoul(s.substr(start,i-start));
        total += atom.at(symbol)*n;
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
