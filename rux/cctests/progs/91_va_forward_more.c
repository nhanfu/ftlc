#include <stdio.h>
#include <stdarg.h>

static int to_stdout(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vfprintf(stdout, fmt, ap);
    va_end(ap);
    return n;
}

static int to_buf(char *buf, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsprintf(buf, fmt, ap);
    va_end(ap);
    return n;
}

static int to_nbuf(char *buf, int cap, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, (size_t)cap, fmt, ap);
    va_end(ap);
    return n;
}

int main(void) {
    char buf[64];
    int n = to_stdout("%s:%d:%.1f\n", "log", 12, 3.5);
    int m = to_buf(buf, "[%04d|%s]", 7, "ok");
    printf("%d %s %d\n", n, buf, m);
    char small[8];
    int k = to_nbuf(small, sizeof small, "%s-%d", "toolong", 99);
    printf("%d %s\n", k, small);
    return 0;
}
