#include "../headers/utils.hpp"
#include <iostream>
#include <cmath>

extern "C" constexpr size_t numCommands = 2;
extern "C" const char* const commands[numCommands] = {"mylog", "myln"};

extern "C" {
    void mylog(std::string& args) {
        auto [num, _] = utils::nextDouble(args);
        std::cout << "log10(" << num << ") = " << log10(num) << '\n';
    }

    void myln(std::string& args) {
        auto [num, _] = utils::nextDouble(args);
        std::cout << "ln(" << num << ") = " << log(num) << '\n';
    }
}