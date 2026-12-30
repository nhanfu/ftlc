#include <stdio.h>
#include <stdarg.h>
static int say(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vfprintf(stdout, fmt, ap);
    va_end(ap);
    return n;
}
int main(void) {
    int n = say("%s has %d items (%.1f%%)\n", "cart", 3, 42.5);
    printf("wrote %d\n", n);
    char buf[64];
    int m = 0;
    m = snprintf(buf, sizeof buf, "%-6s|", "ab");
    printf("%s %d\n", buf, m);
    return 0;
}
