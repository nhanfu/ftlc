#include <stdio.h>
static const char *classify(int n) {
    switch (n % 6) {
    case 0: return "zero";
    case 1:
    case 2: return "low";
    case 3: {
        int x = n * 2;
        if (x > 10) return "big3";
        return "three";
    }
    default: return "other";
    }
}
int main(void) {
    for (int i = 0; i < 8; i++) printf("%d:%s ", i, classify(i));
    putchar('\n');
    int i = 0, total = 0;
loop:
    if (i >= 5) goto done;
    total += i;
    i++;
    goto loop;
done:
    printf("total=%d\n", total);
    int k = 3;
    switch (k) {
        case 1: printf("one\n");
        case 3: printf("three\n");
        case 4: printf("four\n"); break;
        case 5: printf("five\n");
    }
    return 0;
}
