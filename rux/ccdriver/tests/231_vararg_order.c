/* variadic arguments with side effects are evaluated from the last to the first */
#include <stdio.h>
#include <stdarg.h>
static int n;
static unsigned g = 100;
static int nxt(void) { return ++n; }
static int bump(void) { g = g * 31u + 1; return 1; }
static void v(int k, ...) {
    va_list ap;
    va_start(ap, k);
    for (int i = 0; i < k; i++) printf("%lld ", va_arg(ap, long long));
    printf("\n");
    va_end(ap);
}
static void f3(int a, int b, int c) { printf("%d %d %d\n", a, b, c); }
int main(void) {
    printf("%d %d %d\n", nxt(), nxt(), nxt());
    v(3, (long long)nxt(), (long long)nxt(), (long long)nxt());
    f3(nxt(), nxt(), nxt());
    void (*fp)(int, ...) = v;
    fp(2, (long long)nxt(), (long long)nxt());
    void (*fq)(int, int, int) = f3;
    fq(nxt(), nxt(), nxt());
    g += bump();
    printf("%u\n", g);
    g += (unsigned)nxt() + bump();
    printf("%u\n", g);
    v(4, (long long)g, (long long)bump(), (long long)g, (long long)nxt());
    return 0;
}
