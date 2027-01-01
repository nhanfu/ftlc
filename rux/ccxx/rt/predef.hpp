typedef unsigned long size_t;
typedef long ssize_t;
typedef long ptrdiff_t;
typedef long intptr_t;
typedef unsigned long uintptr_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long int64_t;
typedef unsigned long uint64_t;
int __ftl_exc;
long __ftl_exc_i;
double __ftl_exc_d;
void *__ftl_exc_p;
void __ftl_terminate();
void *__ftl_exc_alloc(long n);
void *__ftl_std_stream(int k);
struct __ftl_file;
struct __ftl_never;
typedef __ftl_file FILE;
int __builtin_popcountll(unsigned long x) {
    int n = 0;
    for (; x; x &= x - 1)
        n++;
    return n;
}
int __builtin_popcountl(unsigned long x) { return __builtin_popcountll(x); }
int __builtin_popcount(unsigned x) { return __builtin_popcountll((unsigned long)x); }
int __builtin_parity(unsigned x) { return __builtin_popcount(x) & 1; }
int __builtin_parityll(unsigned long x) { return __builtin_popcountll(x) & 1; }
int __builtin_ctzll(unsigned long x) {
    int n = 0;
    while (n < 64 && !((x >> n) & 1ul))
        n++;
    return n;
}
int __builtin_ctzl(unsigned long x) { return __builtin_ctzll(x); }
int __builtin_ctz(unsigned x) { return __builtin_ctzll((unsigned long)x); }
int __builtin_clzll(unsigned long x) {
    int n = 0;
    while (n < 64 && !((x << n) >> 63))
        n++;
    return n;
}
int __builtin_clzl(unsigned long x) { return __builtin_clzll(x); }
int __builtin_clz(unsigned x) { return __builtin_clzll((unsigned long)x) - 32; }
