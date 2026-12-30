#include <stdio.h>
#include <string.h>
int main(void) {
    char line[] = "  alpha, beta;;gamma   delta ";
    const char *sep = " ,;";
    int count = 0;
    for (char *t = strtok(line, sep); t; t = strtok(NULL, sep)) {
        printf("<%s>", t);
        count++;
    }
    printf("\ncount=%d\n", count);
    return 0;
}
