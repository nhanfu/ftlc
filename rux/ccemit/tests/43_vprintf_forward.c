#include <stdio.h>
#include <stdarg.h>

/* a packed variadic FTLC call forwarded to vprintf as a va_list: the integer and string arguments are read by glibc
   from the va_list that ccemit builds for the call */
static void lg(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
}

int main(void) {
    lg("%d\n", 7);
    lg("%d %s\n", 42, "str");
    return 0;
}
