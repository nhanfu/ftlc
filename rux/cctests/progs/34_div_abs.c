#include <stdio.h>
#include <stdlib.h>
int main(void) {
    div_t d = div(-17, 5);
    ldiv_t l = ldiv(100000000000L, -7L);
    printf("%d %d\n", d.quot, d.rem);
    printf("%ld %ld\n", l.quot, l.rem);
    printf("%d %ld %d\n", abs(-9), labs(-70000000000L), abs(-2147483647));
    return 0;
}
