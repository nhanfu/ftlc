// static functions nothing reaches are left out, as FTLC does: their calls of
// undefined functions must not reach the linker
#include <stdio.h>
#include <stdlib.h>

void link_error(void);

static void unused(void) { link_error(); }
static inline void unused_inline(void) { link_error(); }

// dead pair that calls itself, and a function whose address only dead code takes
static int pong(int n);
static int ping(int n) { link_error(); return n ? pong(n - 1) : 0; }
static int pong(int n) { return ping(n); }
static int only_dead_takes_me(void) { link_error(); return 1; }
static void dead_taker(void) { int (*p)(void) = only_dead_takes_me; p(); }

// these are reached and stay
static int by_table(int x) { return x + 1; }
static int by_struct(int x) { return x + 2; }
static int by_local_static(int x) { return x + 3; }
static int by_value(int x) { return x + 4; }
static int by_compare(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int deep(int x) { return x * 3; }
static int middle(int x) { return deep(x) + 1; }
static void on_exit_here(void) { printf("bye\n"); }
static void before_main(void) __attribute__((constructor));
static int seen;
static void before_main(void) { seen = 10; }

static int (*table[])(int) = { by_table };
struct ops { int n; int (*f)(int); };
static struct ops ops = { 1, by_struct };

static int (*pick(int i))(int) {
    static int (*local)(int) = by_local_static;
    return i ? local : by_value;
}

int main(int argc, char **argv) {
    int v[3] = { 3, 1, 2 };
    atexit(on_exit_here);
    qsort(v, 3, sizeof v[0], by_compare);
    printf("%d %d %d %d\n", table[0](argc), ops.f(argc), pick(argc)(argc), pick(0)(argc));
    printf("%d %d %d\n", middle(argc), seen, v[0] * 100 + v[1] * 10 + v[2]);
    return 0;
}
