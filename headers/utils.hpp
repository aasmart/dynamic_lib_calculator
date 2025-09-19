#include <string>

namespace utils {
    auto nextDouble(const std::string& str) -> std::pair<double, size_t>;
    auto nextString(const std::string& str) -> std::pair<std::string, size_t>;   
}