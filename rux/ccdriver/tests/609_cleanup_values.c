/* cleanup variables where a value has to survive the calls: statement expressions, and return of a void call */
#include <stdio.h>
#define CL(f) __attribute__((cleanup(f)))
static void pint(int *p) { printf("drop %d\n", *p); *p = -1; }
struct S { int a, b; };
static void pf(void) { puts("pf"); }
void rv(void) { int a CL(pint) = 3; return pf(); }
int loop(void) {
    int sum = 0;
    for (int i = 0; i < 4; i++) {
        sum += ({ int q CL(pint) = i; if (i == 3) break; q * 10; });
    }
    return sum;
}
int early(int m) { int r = ({ int q CL(pint) = 5; if (m) return q + 1; q; }); return r * 2; }
int main(void) {
    rv();
    int r = ({ int q CL(pint) = 70; q + 1; });
    printf("%d\n", r);
    printf("%d\n", ({ int a CL(pint) = 1; int b CL(pint) = 2; a + b; }) * 100);
    struct S s = ({ int a CL(pint) = 8; struct S t = {a, a + 1}; t; });
    printf("%d %d\n", s.a, s.b);
    double d = ({ int a CL(pint) = 3; a / 2.0; });
    printf("%g\n", d);
    ({ int a CL(pint) = 9; pf(); });
    ({ int a CL(pint) = 10; });
    int n = ({ int a CL(pint) = 11; ({ int b CL(pint) = 12; a + b; }) + 1; });
    printf("%d\n", n);
    printf("%d\n", loop());
    printf("%d\n", early(0));
    printf("%d\n", early(1));
    return 0;
}
