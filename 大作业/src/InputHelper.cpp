#include "InputHelper.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <thread>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace ConsoleColor {
    bool g_useAnsiColor = true;
    const char* reset()   { return g_useAnsiColor ? "\033[0m"  : ""; }
    const char* bold()    { return g_useAnsiColor ? "\033[1m"  : ""; }
    const char* red()     { return g_useAnsiColor ? "\033[91m" : ""; }
    const char* green()   { return g_useAnsiColor ? "\033[92m" : ""; }
    const char* yellow()  { return g_useAnsiColor ? "\033[93m" : ""; }
    const char* blue()    { return g_useAnsiColor ? "\033[94m" : ""; }
    const char* magenta() { return g_useAnsiColor ? "\033[95m" : ""; }
    const char* cyan()    { return g_useAnsiColor ? "\033[96m" : ""; }
    const char* gray()    { return g_useAnsiColor ? "\033[90m" : ""; }
}

void InputHelper::initTerminal() {
#ifdef _WIN32
    // 设置控制台输入输出为 UTF-8 编码，避免中文乱码
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // 启用 Windows 10/11 虚拟终端 ANSI 转义颜色支持；若不支持则自动降级为纯文本无颜色模式
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            if (!SetConsoleMode(hOut, dwMode)) {
                ConsoleColor::g_useAnsiColor = false;
            }
        } else {
            // 被重定向到文件或管道时，关闭 ANSI 控制码保证输出干净整洁
            ConsoleColor::g_useAnsiColor = false;
        }
    }
#endif
}

void InputHelper::clearScreen() {
    if (ConsoleColor::g_useAnsiColor) {
        std::cout << "\033[2J\033[H" << std::flush;
    } else {
        std::cout << "\n------------------------------------------------------------\n";
    }
}

void InputHelper::sleepMs(int ms) {
    if (ms > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
}

std::string InputHelper::trim(const std::string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

std::string InputHelper::readLineTrimmed(const std::string& prompt) {
    if (!prompt.empty()) {
        std::cout << prompt << std::flush;
    }
    std::string line;
    if (!std::getline(std::cin, line)) {
        // 遇到 EOF（如管道自动化测试结束）安全退出避免死循环
        std::cout << "\n[系统提示] 检测到输入流结束(EOF)，程序安全退出。\n";
        std::exit(0);
    }
    return trim(line);
}

int InputHelper::readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string input = readLineTrimmed(prompt);
        if (input.empty()) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] 输入不能为空，请输入 "
                      << minVal << " ~ " << maxVal << " 之间的整数。\n" << ConsoleColor::reset();
            continue;
        }
        try {
            size_t pos = 0;
            long long val = std::stoll(input, &pos);
            if (pos != input.size()) {
                std::cout << ConsoleColor::yellow() << "  [输入错误] 包含多余非法字符 '" << input.substr(pos)
                          << "'，请重新输入纯整数。\n" << ConsoleColor::reset();
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << ConsoleColor::yellow() << "  [范围越界] 数值超出有效范围 [" << minVal
                          << ", " << maxVal << "]，请重新输入。\n" << ConsoleColor::reset();
                continue;
            }
            return static_cast<int>(val);
        } catch (...) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] '" << input
                      << "' 不是合法整数，请重新输入。\n" << ConsoleColor::reset();
        }
    }
}

int InputHelper::readIntWithDefault(const std::string& prompt, int minVal, int maxVal, int defaultVal) {
    while (true) {
        std::ostringstream oss;
        oss << prompt << " [默认=" << defaultVal << ", 范围 " << minVal << "~" << maxVal << "]: ";
        std::string input = readLineTrimmed(oss.str());
        if (input.empty()) {
            return defaultVal;
        }
        try {
            size_t pos = 0;
            long long val = std::stoll(input, &pos);
            if (pos != input.size() || val < minVal || val > maxVal) {
                std::cout << ConsoleColor::yellow() << "  [输入无效] 请输入 " << minVal << " ~ " << maxVal
                          << " 之间的整数，或直接按回车使用默认值。\n" << ConsoleColor::reset();
                continue;
            }
            return static_cast<int>(val);
        } catch (...) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] 非法整数格式，请重输。\n" << ConsoleColor::reset();
        }
    }
}

double InputHelper::readDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::string input = readLineTrimmed(prompt);
        if (input.empty()) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] 输入不能为空，请输入 "
                      << minVal << " ~ " << maxVal << " 之间的数值。\n" << ConsoleColor::reset();
            continue;
        }
        try {
            size_t pos = 0;
            double val = std::stod(input, &pos);
            if (pos != input.size()) {
                std::cout << ConsoleColor::yellow() << "  [输入错误] 包含非法字符，请输入有效浮点数。\n"
                          << ConsoleColor::reset();
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << ConsoleColor::yellow() << "  [范围越界] 数值必须在 [" << minVal
                          << ", " << maxVal << "] 范围内。\n" << ConsoleColor::reset();
                continue;
            }
            return val;
        } catch (...) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] 非法数字格式，请重输。\n" << ConsoleColor::reset();
        }
    }
}

double InputHelper::readDoubleWithDefault(const std::string& prompt, double minVal, double maxVal, double defaultVal) {
    while (true) {
        std::ostringstream oss;
        oss << prompt << " [默认=" << defaultVal << ", 范围 " << minVal << "~" << maxVal << "]: ";
        std::string input = readLineTrimmed(oss.str());
        if (input.empty()) {
            return defaultVal;
        }
        try {
            size_t pos = 0;
            double val = std::stod(input, &pos);
            if (pos != input.size() || val < minVal || val > maxVal) {
                std::cout << ConsoleColor::yellow() << "  [输入无效] 请输入 [" << minVal << ", " << maxVal
                          << "] 范围内的数字，或直接按回车保留默认值。\n" << ConsoleColor::reset();
                continue;
            }
            return val;
        } catch (...) {
            std::cout << ConsoleColor::yellow() << "  [输入错误] 非法数字格式，请重输。\n" << ConsoleColor::reset();
        }
    }
}

bool InputHelper::readYesNo(const std::string& prompt, bool defaultYes) {
    while (true) {
        std::string suffix = defaultYes ? " [Y/n]: " : " [y/N]: ";
        std::string input = readLineTrimmed(prompt + suffix);
        if (input.empty()) return defaultYes;
        if (input == "y" || input == "Y" || input == "yes" || input == "YES" || input == "1") return true;
        if (input == "n" || input == "N" || input == "no" || input == "NO" || input == "0") return false;
        std::cout << ConsoleColor::yellow() << "  [输入提示] 请输入 y (是) 或 n (否)。\n" << ConsoleColor::reset();
    }
}

void InputHelper::waitForEnter(const std::string& prompt) {
    readLineTrimmed(prompt);
}
