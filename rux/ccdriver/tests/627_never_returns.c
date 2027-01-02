// functions that never return, and ones that only sometimes do
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>

static jmp_buf back;
static void jump(int v) { longjmp(back, v); }
static void stop_or_go(int x) { if (x > 100) exit(9); printf("go %d\n", x); }
static int pick(int x) {
    switch (x & 3) {
    case 0: return 10;
    case 1: return 11;
    case 2: return 12;
    }
    return 13;
}
static void last(int total) { printf("total %d\n", total); exit(total & 63); }
static void through(int total) { last(total); }

int main(int argc, char **argv) {
    (void)argv;
    volatile int seen = 0;
    int got = setjmp(back);
    if (got < 3) {
        seen += got;
        stop_or_go(got);
        jump(got + 1);
    }
    int total = seen;
    for (int i = 0; i < 9; i++) total += pick(i + argc);
    if (total > 0) through(total);
    puts("not reached");
    return 1;
}
