#include <stdio.h>
#include <stdlib.h>
int main(void) {
    char *end;
    long a = strtol("  -1234xyz", &end, 10);
    printf("%ld rest=%s\n", a, end);
    unsigned long b = strtoul("ff", NULL, 16);
    printf("%lu\n", b);
    long c = strtol("0x1A", NULL, 0);
    printf("%ld\n", c);
    double d = strtod("3.75e2abc", &end);
    printf("%g rest=%s\n", d, end);
    printf("%d %ld %.3f\n", atoi("77"), atol("-99999"), atof("0.125"));
    long long big = strtoll("-9223372036854775807", NULL, 10);
    printf("%lld\n", big);
    return 0;
}
