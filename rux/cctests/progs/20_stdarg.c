#include <stdio.h>
#include <stdarg.h>
static int sum(int count, ...) {
    va_list ap;
    va_start(ap, count);
    int s = 0;
    for (int i = 0; i < count; i++) s += va_arg(ap, int);
    va_end(ap);
    return s;
}
static void logf_(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    printf("[log] ");
    vprintf(fmt, ap);
    printf("\n");
    va_end(ap);
}
static double avg(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double t = 0;
    while (n--) t += va_arg(ap, double);
    va_end(ap);
    return t;
}
int main(void) {
    printf("%d %d\n", sum(3, 1, 2, 3), sum(0));
    logf_("x=%d s=%s d=%.2f", 7, "str", 1.25);
    printf("%.2f\n", avg(3, 1.0, 2.5, 3.5));
    return 0;
}
