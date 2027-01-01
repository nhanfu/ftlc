/* cpuid, lea through operands, a barrier and a system call */
#include <stdio.h>
int main(void) {
    unsigned a, b, c, d;
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(0), "c"(0));
    unsigned long long x = 5, y;
    __asm__("lea 3(%1,%1,2), %0" : "=r"(y) : "r"(x));
    __asm__ volatile("" ::: "memory");
    long ret;
    __asm__ volatile("syscall" : "=a"(ret) : "a"(1L), "D"(1L), "S"("hi\n"), "d"(3L) : "rcx", "r11", "memory");
    printf("%u %llu %ld\n", a > 0, y, ret);
    return 0;
}
