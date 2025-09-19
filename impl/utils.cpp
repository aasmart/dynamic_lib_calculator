#include "../headers/utils.hpp"

auto utils::nextDouble(const std::string &str) -> std::pair<double, size_t> {
    size_t start = 0;
    while(start < str.size() && std::isdigit(str[start]) == 0 && str[start] != '.') {
        ++start;
    }

    size_t i = start;
    while(i < str.size() && str[i] != ' ' && (std::isdigit(str[i]) != 0 || str[i] == '.')) {
        ++i;
    }

    std::string num = str.substr(start, i);
    return { std::stod(num), i + 1 };
}

auto utils::nextString(const std::string &str) -> std::pair<std::string, size_t> {
    size_t start = 0;
    while(start < str.size() && str[start] == ' ') {
        ++start;
    }

    size_t i = start;
    while(i < str.size() && str[i] != ' ') {
        ++i;
    }

    std::string res = str.substr(start, i);
    return { res, i + 1 };
}
