#include <stdio.h>
#include <setjmp.h>

/* longjmp with value 0 resumes setjmp with 1, and the frame that set the buffer is the one that resumes */
static jmp_buf env;

static void leave(int v) {
    longjmp(env, v);
}

static int run(int v) {
    int r = setjmp(env);
    if (r == 0) {
        leave(v);
        return -1;
    }
    return r * 10;
}

int main(void) {
    int a = run(0);
    int b = run(4);
    printf("%d %d\n", a, b);
    return a + b;
}
