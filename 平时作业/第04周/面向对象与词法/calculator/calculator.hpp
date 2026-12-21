#pragma once
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// 递归下降。每个层次只处理一组优先级。
class Expression {
    std::string text;
    std::size_t pos = 0;
    double previous;
    int depth = 0;

    void skipSpaces() {
        while (pos < text.size() && std::isspace((unsigned char)text[pos])) {
            ++pos;
        }
    }

    bool take(char ch) {
        skipSpaces();
        if (pos == text.size() || text[pos] != ch) return false;
        ++pos;
        return true;
    }

    [[noreturn]] void error(const std::string& message) const {
        throw std::invalid_argument(message + " at column " + std::to_string(pos+1));
    }

    double check(double value) const {
        if (!std::isfinite(value)) error("result out of range");
        return value;
    }

    double readNumber() {
        auto start = pos;
        bool digit = false;
        while (pos < text.size() && std::isdigit((unsigned char)text[pos])) {
            digit = true;
            ++pos;
        }
        if (takeDecimalPoint()) {
            while (pos < text.size() && std::isdigit((unsigned char)text[pos])) {
                digit = true;
                ++pos;
            }
        }
        if (!digit) error("number expected");
        return std::stod(text.substr(start, pos-start));
    }

    bool takeDecimalPoint() {
        // 小数点必须紧贴数字，不能跳过空白。
        if (pos == text.size() || text[pos] != '.') return false;
        ++pos;
        return true;
    }

    double primary() {
        if (take('(')) {
            double value = sum();
            if (!take(')')) error("missing ')'");
            return value;
        }
        if (text.compare(pos,3,"ans") == 0) {
            pos += 3;
            return previous;
        }
        return readNumber();
    }

    double unary() {
        if (++depth > 128) error("expression nested too deeply");
        double value;
        if (take('+')) value = unary();
        else if (take('-')) value = -unary();
        else value = primary();
        --depth;
        return value;
    }

    double product() {
        double value = unary();
        while (true) {
            if (take('*')) value = check(value * unary());
            else if (take('/')) {
                double divisor = unary();
                if (divisor == 0) error("division by zero");
                value = check(value / divisor);
            } else return value;
        }
    }

    double sum() {
        double value = product();
        while (true) {
            if (take('+')) value = check(value + product());
            else if (take('-')) value = check(value - product());
            else return value;
        }
    }

public:
    Expression(const std::string& source, double ans)
        : text(source), previous(ans) {}

    double evaluate() {
        double result = sum();
        skipSpaces();
        if (pos != text.size()) error("unexpected character");
        return result;
    }
};

struct Entry {
    std::string formula;
    double result;
};

class Calculator {
    std::vector<Entry> entries;
public:
    double calculate(const std::string& formula) {
        double last = entries.empty() ? 0 : entries.back().result;
        Expression expr(formula, last);
        double value = expr.evaluate();
        entries.push_back({formula, value});
        return value;
    }

    const std::vector<Entry>& history() const {
        return entries;
    }

    void clear() {
        entries.clear();
    }
};
