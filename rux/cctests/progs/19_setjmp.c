#include <stdio.h>
#include <setjmp.h>
static jmp_buf env;
static int depth(int n) {
    if (n == 5) longjmp(env, n * 10);
    return depth(n + 1) + 1;
}
int main(void) {
    int r = setjmp(env);
    if (r == 0) {
        printf("first\n");
        depth(0);
        printf("not reached\n");
    } else {
        printf("jumped with %d\n", r);
    }
    return 0;
}
