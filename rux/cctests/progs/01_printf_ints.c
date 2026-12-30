#include <stdio.h>
int main(void) {
    printf("%d %i %u\n", -17, 42, 4000000000u);
    printf("%x %X %o %#x %#o\n", 255, 255, 64, 4096, 8);
    printf("[%5d] [%-5d] [%05d] [%+d] [% d]\n", 42, 42, 42, 42, 42);
    printf("%lld %llu %ld\n", -9000000000000LL, 18000000000000000000ULL, -123456789L);
    printf("%zu %hhd %hd\n", (size_t)99, (signed char)-5, (short)-7);
    printf("%c%c%c\n", 'a', 'B', '0');
    printf("%.5d|%8.3d\n", 7, -7);
    return 0;
}
