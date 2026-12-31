#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <cstdint>
using namespace std;

[[nodiscard]] static int add(int a, int b) { return a + b; }

struct [[maybe_unused]] Stats {
    int64_t total = 0;
    uint32_t count = 0;
    void see(int v) { total += v; ++count; }
};

int main() {
    std::size_t n = std::strlen("abc");
    std::printf("%zu %.3f %d\n", n, std::sqrt(2.0), std::abs(-3));
    [[maybe_unused]] int x = add(1, 2);
    Stats s;
    for (int i = 0; i < 5; ++i) s.see(i);
    int8_t small = 100;
    size_t len = sizeof(s);
    printf("%ld %u %d %zu\n", s.total, s.count, small, len > 8 ? (size_t)1 : (size_t)0);
    switch (x) {
    case 3:
        std::puts("three");
        [[fallthrough]];
    default:
        putchar('\n');
    }
    return 0;
}
