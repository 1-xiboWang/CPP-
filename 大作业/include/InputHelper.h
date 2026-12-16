#ifndef INPUT_HELPER_H
#define INPUT_HELPER_H

#include <string>

namespace ConsoleColor {
    extern bool g_useAnsiColor;
    const char* reset();
    const char* bold();
    const char* red();
    const char* green();
    const char* yellow();
    const char* blue();
    const char* magenta();
    const char* cyan();
    const char* gray();
}

class InputHelper {
public:
    // 初始化 Windows / POSIX 终端（UTF-8 编码与 ANSI 虚拟终端色彩支持）
    static void initTerminal();

    // 清屏与延时（毫秒）
    static void clearScreen();
    static void sleepMs(int ms);

    // 安全读取一行去首尾空白的字符串（处理 EOF）
    static std::string readLineTrimmed(const std::string& prompt = "");

    // 安全读取范围整数 [minVal, maxVal]，对空输入、字母、越界自动友好提示并重输
    static int readInt(const std::string& prompt, int minVal, int maxVal);

    // 安全读取带默认值的范围整数（直接按回车保留 defaultVal）
    static int readIntWithDefault(const std::string& prompt, int minVal, int maxVal, int defaultVal);

    // 安全读取范围浮点数 [minVal, maxVal]
    static double readDouble(const std::string& prompt, double minVal, double maxVal);

    // 安全读取带默认值的范围浮点数（直接按回车保留 defaultVal）
    static double readDoubleWithDefault(const std::string& prompt, double minVal, double maxVal, double defaultVal);

    // 读取是/否确认 (y/n)
    static bool readYesNo(const std::string& prompt, bool defaultYes = true);

    // 按回车键继续
    static void waitForEnter(const std::string& prompt = "\n按 [Enter] 回车键返回菜单...");

    // 去除首尾空白工具
    static std::string trim(const std::string& s);
};

#endif // INPUT_HELPER_H
