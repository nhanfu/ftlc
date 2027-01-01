#include <algorithm>
#include <cstdio>
#include <iterator>
#include <tuple>

struct P {
    int x, y;
    bool operator<(const P &o) const { return std::tie(x, y) < std::tie(o.x, o.y); }
};

int main() {
    int a = 1, b = 2, c = 0, d = 3;
    printf("%d %d\n", std::tie(a, b) < std::tie(c, d), std::tie(b, a) < std::tie(d, c));
    std::tie(a, b) = std::make_tuple(b, a);
    printf("%d %d\n", a, b);
    P ps[] = {{2, 1}, {1, 9}, {1, 2}};
    std::sort(std::begin(ps), std::end(ps));
    for (const P &p : ps)
        printf("%d%d ", p.x, p.y);
    printf("\n%d %d %d %d %d %d\n", __builtin_popcount(255u), __builtin_popcountll(123456789123ULL), __builtin_ctz(8),
           __builtin_clz(1), __builtin_clzll(1ULL << 40), __builtin_ctzll(1ULL << 40));
}
