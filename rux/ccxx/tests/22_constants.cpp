#include <stdio.h>
constexpr int W = 6;
struct A { static constexpr int k = 3; int a[k]; };
namespace cfg { const int size = 4; }
struct B { static const int n = A::k * 2; char buf[n + 1]; };
int main() {
    const int n = 5;
    const int m = n * 2;
    constexpr int h = (m + W) / 4 % 3 << 2;
    int a[A::k];
    int b[cfg::size];
    int c[m];
    int d[sizeof(long) * 2];
    int e[h];
    a[2] = 1; b[3] = 2; c[9] = 3; d[15] = 4; e[h - 1] = 5;
    switch (a[2] + 4) {
    case n: printf("five "); break;
    default: printf("other ");
    }
    printf("%d %d %d %d %d %d %zu %zu %d\n", a[2], b[3], c[9], d[15], e[h - 1], h, sizeof(A), sizeof(B), B::n);
    return 0;
}
