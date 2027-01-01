#include <cstdio>
#include <limits>
#include <cmath>
#include <cctype>
int main() {
    printf("%d %d %lld\n", std::numeric_limits<int>::max(), std::numeric_limits<int>::min(), std::numeric_limits<long long>::max());
    printf("%g %.3f %d %d\n", std::numeric_limits<double>::infinity(), std::sqrt(2.0), std::abs(-3), (int)std::floor(2.7));
    printf("%c%c %d\n", std::toupper('a'), (char)std::tolower('B'), std::isdigit('5') != 0);
    printf("%g %g %g\n", std::pow(2.0, 10), std::fabs(-1.5), std::max(1.0, std::ceil(0.2)));
}
struct More {
    More() {
        printf("%u %d %g %g %g\n", std::numeric_limits<unsigned>::max(), (int)std::numeric_limits<short>::min(),
               std::numeric_limits<double>::max(), std::numeric_limits<double>::lowest(), std::numeric_limits<double>::epsilon());
        size_t z = std::numeric_limits<size_t>::max();
        printf("%zu %d\n", z, (int)std::numeric_limits<char>::max());
        double inf = std::numeric_limits<double>::infinity();
        printf("%g %d %g\n", -inf, inf > 1e308, std::numeric_limits<float>::max());
    }
} more;
