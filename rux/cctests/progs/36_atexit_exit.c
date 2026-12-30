#include <stdio.h>
#include <stdlib.h>
static void bye(void) { printf("atexit handler\n"); }
int main(void) {
    atexit(bye);
    printf("buffered without newline");
    exit(7);
}
