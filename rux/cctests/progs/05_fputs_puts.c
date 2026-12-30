#include <stdio.h>
int main(void) {
    fputs("one\n", stdout);
    puts("two");
    putchar('3');
    fputc('\n', stdout);
    fprintf(stdout, "four %d\n", 4);
    fwrite("five\n", 1, 5, stdout);
    int r = printf("count\n");
    printf("r=%d\n", r);
    return 0;
}
