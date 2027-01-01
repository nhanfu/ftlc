// std::format, std::print and std::println
#include <cstdio>
#include <format>
#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string s = std::format("{} {:.2f} {:>4}| {:<4}| {:^6}|", 1, 2.5, "ab", 42, "mid");
    std::cout << s << std::endl;
    std::cout << std::format("{:05d} {:+} {:x} {:#X} {:o} {:#b}", 42, 7, 255, 255u, 8, 5) << "\n";
    std::cout << std::format("{} {} {} {} {}", 0.1, 100.0, 1e100, -2.5e-7, 123456789.125) << "\n";
    std::cout << std::format("{:8.3f}|{:<10.4g}|{:e}", -3.14159, 12345.678, 0.5) << "\n";
    std::cout << std::format("{} {:d} {} {:d} {}", true, false, 'x', 'A', -9223372036854775807LL) << "\n";
    std::string who = "you";
    std::string_view sv = "view";
    std::cout << std::format("{{{}}} {:*^9} {:.2} {}", who, sv, "long", std::string("temp")) << "\n";
    printf("%d\n", (int)std::format("no fields").size());
}
