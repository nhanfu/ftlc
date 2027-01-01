// literal suffixes: the user's operator"" and those of <string>, <string_view> and <chrono>
#include <chrono>
#include <cstdio>
#include <string>
#include <string_view>
using namespace std::literals;

constexpr double operator""_km(long double v) { return v * 1000; }
constexpr unsigned long long operator""_k(unsigned long long v) { return v * 1024; }
std::string operator""_twice(const char *p, unsigned long n) { return std::string(p, n) + std::string(p, n); }

int main() {
    using namespace std::chrono_literals;
    using namespace std::string_literals;
    printf("%d %.1f %s\n", (int)4_k, (double)1.5_km, "ab"_twice.c_str());
    auto s = "xy"s + "z";
    auto v = "cde"sv;
    printf("%d %s %d\n", (int)s.size(), s.c_str(), (int)v.size());
    auto a = 5ms;
    auto c = (1min).count();
    std::chrono::nanoseconds n = 2us;
    printf("%ld %ld %ld %ld\n", (long)a.count(), (long)c, (long)n.count(), (long)(std::chrono::hours(2)).count());
    std::chrono::duration<double> secs = 250ms;
    int x = 3;
    printf("%.2f %d\n", secs.count(), (int(x)) + 1);
}
