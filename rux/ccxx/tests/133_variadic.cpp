// A program's own variadic functions: declared before they are defined, overloaded, forwarding a `va_list` to
// `vsnprintf`, copying it, and taking structs, floating and narrow arguments.
#include <cstdarg>
#include <cstdio>
#include <string>

struct Loc {
    int line, col;
};

void report(const char *fmt, ...);
static int calls = 0;

static std::string format(const char *fmt, va_list ap) {
    va_list again;
    va_copy(again, ap);
    int n = vsnprintf(nullptr, 0, fmt, ap);
    std::string out((size_t)n, '\0');
    vsnprintf(&out[0], n + 1, fmt, again);
    va_end(again);
    return out;
}

void report(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    printf("[%d] %s\n", ++calls, format(fmt, ap).c_str());
    va_end(ap);
}
void report(Loc at, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    printf("%d:%d: %s\n", at.line, at.col, format(fmt, ap).c_str());
    va_end(ap);
}

static int sum(int n, ...) {
    va_list ap;
    va_start(ap, n);
    int s = 0;
    for (int i = 0; i < n; i++)
        s += va_arg(ap, int);
    Loc l = va_arg(ap, Loc);
    double d = va_arg(ap, double);
    va_list *p = &ap;
    long big = va_arg(*p, long);
    va_end(ap);
    return s + l.line * 100 + l.col * 10 + (int)(d * 2) + (int)(big >> 32);
}

int main() {
    char c = 'x';
    short sh = -2;
    float f = 1.5f;
    Loc at = {3, 4};
    report("%c %d %.2f %s", c, sh, f, "str");
    report("none");
    report(at, "%ld and %d", 1L << 40, calls);
    printf("%d\n", sum(3, 1, c, sh, at, 2.5, 7L << 32));
    printf("%d\n", sum(0, at, f, 0L));
    return 0;
}
