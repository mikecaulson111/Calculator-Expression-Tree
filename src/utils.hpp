#ifndef UTILS_HPP
#define UTILS_HPP

namespace color {
    inline constexpr std::string_view reset   = "\033[0m";
    inline constexpr std::string_view red     = "\033[31m";
    inline constexpr std::string_view green   = "\033[32m";
    inline constexpr std::string_view yellow  = "\033[33m";
    inline constexpr std::string_view blue    = "\033[34m";
    inline constexpr std::string_view magenta = "\033[35m";
    inline constexpr std::string_view cyan    = "\033[36m";
    inline constexpr std::string_view bold    = "\033[1m";
}

#endif /* UTILS_HPP */
