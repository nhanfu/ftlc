#include <stdio.h>
#define STR(x) #x
#define XSTR(x) STR(x)
#define CAT(a, b) a##b
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define VARG(fmt, ...) printf(fmt "\n", __VA_ARGS__)
#ifdef NOT_DEFINED
#error should not happen
#endif
#if defined(__STDC__) && __STDC_VERSION__ >= 199901L
#define HAVE_C99 1
#else
#define HAVE_C99 0
#endif
int main(void) {
    int CAT(var, 1) = 5;
    printf("%s %s\n", STR(hello world), XSTR(SQUARE(4)));
    printf("%d %d\n", var1, MAX(SQUARE(3), 8));
    VARG("%d-%d", 1, 2);
    printf("c99=%d\n", HAVE_C99);
    return 0;
}
