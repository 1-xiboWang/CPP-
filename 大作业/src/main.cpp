#include "InputHelper.h"
#include "MenuUI.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    InputHelper::initTerminal();

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--no-color") {
            ConsoleColor::g_useAnsiColor = false;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "网格机器人强化学习系统 (Project 15 - Tabular Q-Learning)\n"
                      << "用法: grid_robot_rl [--no-color] [--help]\n"
                      << "  --no-color   禁用 ANSI 终端彩色转义码\n"
                      << "  --help       显示此帮助信息\n";
            return 0;
        }
    }

    MenuUI app;
    app.run();
    return 0;
}
