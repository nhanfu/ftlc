#include <stdarg.h>
struct P { long a; long b; };
long v(int n, ...) { va_list ap; long s = 0; va_start(ap, n); for (int i = 0; i < n; ++i) s += va_arg(ap, long); va_end(ap); return s; }
long k(struct P p) { return p.a + p.b; }
int main(void) { struct P p; p.a = 4; p.b = 5; return (int)(k(p) + v(2, 1L, 2L)); }
