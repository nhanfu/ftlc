#include <cstdio>
#include <array>
constexpr int sq(int x) { return x * x; }
constexpr int fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }
constexpr int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}
constexpr bool is_prime(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d) {
        if (n % d == 0) return false;
    }
    return true;
}
constexpr int count_primes(int n) {
    int c = 0;
    int i = 0;
    do {
        if (is_prime(i)) c++;
        i++;
    } while (i < n);
    return c;
}
constexpr long sum(int n) {
    long s = 0;
    for (int i = 1; i <= n; i++) {
        if (i % 2 == 0) continue;
        s += i;
    }
    while (s > 100) s -= 100;
    return s;
}
constexpr unsigned long mix(unsigned long x) {
    for (int k = 0; k < 3; k++) {
        x ^= x >> 7;
        x *= 1099511628211ul;
    }
    return x;
}
constexpr int N = 4;
const int M = N * 2 + 1;
template <int K> struct Buf { int v[K]; };
namespace m {
constexpr int dbl(int x) { return 2 * x; }
int table[dbl(4)];
}
enum { E = gcd(48, 18), P = count_primes(50) };
static_assert(gcd(12, 8) == 4, "gcd");
template <class T> void report(T x) {
    if constexpr (N > 3) printf("big %d\n", x);
    else printf("small\n");
}

int main() {
    int a[sq(3)];
    a[8] = 1;
    printf("%zu %d\n", sizeof(a) / sizeof(a[0]), a[8]);
    constexpr int F = fact(5);
    int b[fact(4)]{};
    switch (F) {
        case fact(5): printf("y"); break;
        default: printf("n");
    }
    printf(" %d %zu\n", F, sizeof(b) / 4);
    bool c[N > 5 ? N : 5]{};
    int d[sizeof(long) * N]{};
    printf("%zu %zu\n", sizeof(c), sizeof(d) / 4);
    constexpr long S = sum(100);
    constexpr unsigned long H = mix(1234567ul);
    int e[sum(9)];
    printf("%ld %zu %lu %d\n", S, sizeof(e) / 4, H, (int)(H % 97));
    int f[E + P]{};
    constexpr int k = count_primes(100);
    printf("%d %d %zu %zu %d\n", E, P, sizeof(f) / 4, sizeof(m::table) / 4, k);
    Buf<N * 2> g{};
    Buf<8> h = g;
    Buf<N + 1> i{};
    Buf<M> j{};
    Buf<9> l = j;
    Buf<1 << 3> o = h;
    printf("%zu %zu %zu %zu\n", sizeof(h) / 4, sizeof(i) / 4, sizeof(l) / 4, sizeof(o) / 4);
    std::array<int, N> p{1, 2, 3, 4};
    std::array<int, 4> q = p;
    std::array<int, N + 1> r{};
    printf("%zu %d %zu\n", q.size(), q[3], r.size());
    report(7);
}
