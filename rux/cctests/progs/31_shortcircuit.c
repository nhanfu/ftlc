#include <stdio.h>
static int calls = 0;
static int touch(int v) { calls++; return v; }
int main(void) {
    int r1 = touch(0) && touch(1);
    int r2 = touch(1) || touch(2);
    int r3 = touch(1) && touch(0) || touch(3);
    int r4 = touch(0) ? touch(10) : touch(20);
    printf("%d %d %d %d calls=%d\n", r1, r2, r3, r4, calls);
    int i = 0;
    int v[4] = {0};
    v[i++] = i;
    printf("%d %d %d\n", v[0], v[1], i);
    return 0;
}
