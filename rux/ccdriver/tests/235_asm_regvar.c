/* register variables give an asm operand its register (system calls) */
#include <stdio.h>
static long sys6(long n, long a1, long a2, long a3, long a4, long a5) {
    long ret;
    register long r10 __asm__("r10") = a4;
    register long r8 __asm__("r8") = a5;
    register long r9 asm("r9") = 0;
    __asm__ volatile("syscall" : "=a"(ret) : "a"(n), "D"(a1), "S"(a2), "d"(a3), "r"(r10), "r"(r8), "r"(r9) : "rcx", "r11", "memory");
    return ret;
}
int main(void) {
    const char *m = "six args\n";
    long r = sys6(1, 1, (long)m, 9, 0, 0);
    long p = sys6(9, 0, 4096, 3, 0x22, -1);
    *(char *)p = 'x';
    printf("%ld %c\n", r, *(char *)p);
    return 0;
}
