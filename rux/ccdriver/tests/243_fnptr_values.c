// a function used as a value is its address wherever it goes: a union member, an integer, a variadic argument, a
// compare, a return value that is not typed as a function pointer, and a signal handler
#include <stdio.h>
#include <string.h>
#include <signal.h>
static volatile sig_atomic_t got;
static void h(int s) { got = s; }
static void g(int s) { got = s + 100; }
typedef void (*sh_t)(int);
struct A { union { sh_t a; void (*b)(int, void *); } u; int f; };
static void *addr(void) { return (void *)h; }
static long num(sh_t p) { return (long)p; }
int main(void) {
    struct A x = {0};
    x.u.a = h;
    union { sh_t a; long l; } w = {0};
    w.a = g;
    long n = (long)h;
    long two[2] = {0};
    two[1] = (long)g;
    printf("%d %d %d %d\n", x.u.a == h, (void *)x.u.b == (void *)h, w.a == g, w.a != h);
    printf("%d %d %d %d\n", n == (long)h, addr() == (void *)h, num(g) == two[1], w.l == num(g));
    char s[40];
    snprintf(s, sizeof s, "%p", (void *)h);
    char t[40];
    snprintf(t, sizeof t, "%p", addr());
    printf("%d\n", strcmp(s, t) == 0);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = h;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, 0);
    raise(SIGUSR1);
    printf("%d\n", got == SIGUSR1);
    struct sigaction old;
    signal(SIGUSR2, g);
    sigaction(SIGUSR2, 0, &old);
    raise(SIGUSR2);
    printf("%d %d\n", old.sa_handler == g, got == SIGUSR2 + 100);
    return 0;
}
