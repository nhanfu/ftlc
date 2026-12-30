#include <stdio.h>
int main(int argc, char **argv) {
    (void)argv;
    printf("argc=%d\n", argc);
    fflush(stdout);
    return argc + 41;
}
