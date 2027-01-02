// Element-wise loops over 8, 16, 32 and 64 bit lanes: copy, arithmetic, logic,
// shifts by a constant and invariant operands, over lengths with a remainder.
#include <stdio.h>
#define N 1100
static char c1[N], c2[N], c3[N];
static short s1[N], s2[N];
static int i1[N], i2[N];
static unsigned u1[N], u2[N];
static long l1[N], l2[N], l3[N];
int g_step;

__attribute__((noinline)) static void copy8(long n) { for (long i = 0; i < n; i++) c1[i] = c2[i]; }
__attribute__((noinline)) static void add8(long n) { for (long i = 0; i < n; i++) c1[i] = c2[i] + c3[i]; }
__attribute__((noinline)) static void inv8(long n) { for (long i = 0; i < n; i++) c3[i] = c1[i] + (char)g_step; }
__attribute__((noinline)) static void inv8k(void) { for (long i = 0; i < N - 76; i++) c1[i] = c3[i] + (char)g_step; }
__attribute__((noinline)) static void and8(long n) { for (long i = 0; i < n; i++) c2[i] = c1[i] & 15; }
__attribute__((noinline)) static void add16(long n) { for (long i = 0; i < n; i++) s1[i] = s2[i] + 300; }
__attribute__((noinline)) static void mul16(long n) { for (long i = 0; i < n; i++) s2[i] = s1[i] * s2[i]; }
__attribute__((noinline)) static void xor16(long n) { for (long i = 0; i < n; i++) s1[i] = s1[i] ^ s2[i]; }
__attribute__((noinline)) static void shl32(long n) { for (long i = 0; i < n; i++) i1[i] = i2[i] << 2; }
__attribute__((noinline)) static void sar32(long n) { for (long i = 0; i < n; i++) i2[i] = i1[i] >> 3; }
__attribute__((noinline)) static void shr32(long n) { for (long i = 0; i < n; i++) u1[i] = u2[i] >> 5; }
__attribute__((noinline)) static void sub64(long n) { for (long i = 0; i < n; i++) l1[i] = l2[i] - l3[i]; }

// pointer operands: the ranges may overlap, so the vector form sits behind guards
__attribute__((noinline)) static void addp(char *a, const char *b, long n) { for (long i = 0; i < n; i++) a[i] = b[i] + 1; }
__attribute__((noinline)) static void cpyp(short *a, const short *b, long n) { for (long i = 0; i < n; i++) a[i] = b[i]; }

static unsigned long hash(const void *p, long n) {
    const unsigned char *b = p;
    unsigned long h = 1469598103934665603UL;
    for (long i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211UL;
    return h;
}

int main(void) {
    static const long lens[] = {0, 1, 7, 31, 32, 33, 63, 64, 65, 127, 1000, 1024, N};
    for (int t = 0; t < (int)(sizeof lens / sizeof *lens); t++) {
        long n = lens[t];
        for (long i = 0; i < N; i++) {
            c1[i] = i * 7; c2[i] = i * 13 + 1; c3[i] = i * 3;
            s1[i] = i * 251; s2[i] = i * 509 - 9000;
            i1[i] = i * 100003 - 7; i2[i] = i * 65537 - 500000;
            u1[i] = i; u2[i] = i * 2654435761u;
            l1[i] = i; l2[i] = i * 1000000007L; l3[i] = i * 31;
        }
        g_step = (int)n + 200;
        copy8(n); add8(n); inv8(n); inv8k(); and8(n); add16(n); mul16(n); xor16(n);
        shl32(n); sar32(n); shr32(n); sub64(n);
        long m = n < N - 40 ? n : N - 40;
        static const int shift[] = {0, 1, 2, 15, 16, 31, 32, 33};
        for (int k = 0; k < 8; k++) {
            addp(c1 + shift[k], c1, m); addp(c2, c2 + shift[k], m);
            cpyp(s1 + shift[k], s1, m); cpyp(s2, s2 + shift[k], m);
        }
        printf("%ld %lx %lx %lx %lx %lx %lx %lx %lx\n", n, hash(c1, sizeof c1), hash(c2, sizeof c2),
               hash(c3, sizeof c3), hash(s1, sizeof s1) ^ hash(s2, sizeof s2), hash(i1, sizeof i1),
               hash(i2, sizeof i2), hash(u1, sizeof u1), hash(l1, sizeof l1));
    }
    return 0;
}
