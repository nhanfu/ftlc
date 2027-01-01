// std::views::iota, and range-for over a pipeline of view adaptors
#include <cstdio>
#include <map>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    for (int x : std::views::iota(1, 5)) printf("%d", x);
    printf(" ");
    for (int x : v | std::views::filter([](int x) { return x % 2 == 0; })) printf("%d", x);
    printf(" ");
    for (int x : v | std::views::transform([](int x) { return x * x; })) printf("%d,", x);
    printf(" ");
    int k = 3;
    for (int x : v | std::views::filter([k](int x) { return x > k; }) | std::views::transform([](int x) { return x * 10; }))
        printf("%d,", x);
    printf(" ");
    for (int x : v | std::views::reverse) printf("%d", x);
    printf(" ");
    for (int x : v | std::views::take(2)) printf("%d", x);
    for (int x : v | std::views::drop(4)) printf("%d", x);
    printf("\n");
    std::vector<std::string> w{"aa", "b", "ccc"};
    for (const auto &s : w | std::views::filter([](const std::string &s) { return s.size() > 1; })) printf("%s ", s.c_str());
    for (auto n : w | std::views::transform([](const std::string &s) { return (int)s.size(); })) printf("%d", n);
    int t = 0;
    for (int x : std::views::iota(0, 10) | std::views::filter([](int x) { return x % 2 == 0; })) t += x;
    printf(" %d\n", t);
    for (int x : std::views::iota(1, 6) | std::views::transform([](int x) { return x * x; }) | std::views::drop(1) |
                     std::views::take(3))
        if (x > 0) printf("%d,", x);
    printf("\n");
    std::map<int, std::string> m{{1, "one"}, {2, "two"}};
    for (int key : m | std::views::keys) printf("%d", key);
    for (const auto &value : m | std::views::values) printf(" %s", value.c_str());
    for (auto &x : v | std::views::filter([](int x) { return x > 4; })) x = 0;
    for (auto &&x : v) printf(" %d", x);
    for (const int &y : std::views::iota(0, 3)) printf(" %d", y);
    printf("\n");
}
