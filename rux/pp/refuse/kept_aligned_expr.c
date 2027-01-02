// WANT: __rux_a64p1
#define HALF 32
#define LINE_ALIGNED __aligned__(HALF * 2 / (1 << 0))
struct __attribute__((LINE_ALIGNED, packed)) q { char c; int a; };
