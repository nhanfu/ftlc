// the std::ranges algorithms over containers
#include <algorithm>
#include <cstdio>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<int> v{5, 2, 4, 1, 3};
    std::ranges::sort(v);
    for (int x : v) printf("%d", x);
    std::ranges::reverse(v);
    printf(" %d%d ", v[0], v[4]);
    std::ranges::sort(v, [](int a, int b) { return a % 3 < b % 3 || (a % 3 == b % 3 && a < b); });
    for (int x : v) printf("%d", x);
    printf(" %d %d", *std::ranges::find(v, 4), (int)std::ranges::count(v, 2));
    printf(" %d %d", std::ranges::max(v), std::ranges::min(v));
    printf(" %d%d%d", std::ranges::all_of(v, [](int x) { return x > 0; }), std::ranges::any_of(v, [](int x) { return x > 4; }),
           std::ranges::none_of(v, [](int x) { return x == 9; }));
    int sum = 0;
    std::ranges::for_each(v, [&](int x) { sum += x; });
    printf(" %d %d\n", sum, (int)std::ranges::count_if(v, [](int x) { return x % 2 == 1; }));
    std::vector<std::string> w{"pear", "fig", "apple"};
    std::ranges::sort(w);
    for (const auto &s : w) printf("%s ", s.c_str());
    printf("\n");
}
