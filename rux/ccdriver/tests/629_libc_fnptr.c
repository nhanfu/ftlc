// the address of a libc function is one value: in a static initializer, in code and through the ids
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int mine(int x) { return x + 1; }
int (*gm)(int) = mine;
int (*gp)(const char *, ...) = printf;
int (*ga)(const char *) = atoi;
struct { int (*f)(int); int (*h)(int); size_t (*len)(const char *); } s = { mine, abs, strlen };
static void (*raw[])(void) = { (void (*)(void))abs, (void (*)(void))atoi };
int main(void) {
    int (*lp)(const char *, ...) = printf;
    printf("%d %d %d %d %d %d\n", gm == mine, gp == printf, ga == atoi, s.f == mine, s.h == abs, s.len == strlen);
    printf("%d %d %d %d\n", lp == gp, gm == s.f, raw[0] == (void (*)(void))abs, raw[1] == (void (*)(void))ga);
    int (*a)(int) = abs;
    printf("%d %d %d\n", a == s.h, s.h(-3), ((int (*)(int))raw[0])(-4));
    gp("%d %d\n", ga("12"), (int)s.len("four"));
    int (*either)(const char *, ...) = printf != gp ? 0 : printf;
    printf("%d %d %d\n", printf == gp, printf != either, printf && either);
    return 0;
}
