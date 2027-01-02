// <bit>, the <cmath> classifications, and `constinit` and `alignas` on a global.
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>

alignas(16) constinit unsigned aligned_words[2] = {};
alignas(8) inline unsigned more_words[3] = {1, 2, 3};

int main() {
    double d = 1.5;
    std::uint64_t u = std::bit_cast<std::uint64_t>(d);
    float f = std::bit_cast<float>(std::uint32_t(0x40400000u));
    unsigned x = std::rotr(1u, 1), y = std::rotl(0x80000000u, 1);
    printf("%llx %g %x %x\n", (unsigned long long)u, f, x, y);
    printf("%d %d %d %d\n", std::countl_zero(1u), std::countr_zero(8u), std::popcount(255u),
           std::countl_zero(std::uint64_t(0)));
    double z = 0.0, n = z / z, i = 1.0 / z, m = -0.0;
    printf("%d %d %d %d %d %d\n", std::isnan(n), std::isnan(d), std::isinf(i), std::isinf(d), std::signbit(m),
           std::signbit(d));
    printf("%d %d %g %g\n", std::isfinite(d), std::isfinite(i), __builtin_fma(2.0, 3.0, 1.0),
           __builtin_fma(0.1, 10.0, -1.0));
    aligned_words[1] = 7;
    printf("%u %u %d %d\n", aligned_words[1], more_words[2], (int)((std::uintptr_t)aligned_words % 16),
           (int)((std::uintptr_t)more_words % 8));
    return 0;
}
