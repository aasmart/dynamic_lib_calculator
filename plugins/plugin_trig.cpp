#include "../headers/utils.hpp"
#include <iostream>
#include <cmath>

extern "C" constexpr size_t numCommands = 2;
extern "C" const char* const commands[numCommands] = {"mysin", "mycos"};

extern "C" {
    void mysin(std::string& args) {
        auto [num, _] = utils::nextDouble(args);
        std::cout << "sin(" << num << ") = " << sin(num) << '\n';
    }

    void mycos(std::string& args) {
        auto [num, _] = utils::nextDouble(args);
        std::cout << "cos(" << num << ") = " << cos(num) << '\n';
    }
}