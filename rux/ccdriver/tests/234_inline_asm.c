/* inline assembly: flags, matching and named operands, width modifiers, lock prefixes, memory operands, clobbers */
#include <stdio.h>
static inline unsigned long rdtsc(void) { unsigned lo, hi; __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi)); return (unsigned long)hi << 32 | lo; }
static inline int atomic_add(int *p, int v) { __asm__ volatile("lock; xaddl %0, %1" : "+r"(v), "+m"(*p) :: "memory"); return v; }
static inline int cas(long *p, long old, long nw) { long prev; __asm__ volatile("lock cmpxchgq %2, %1" : "=a"(prev), "+m"(*p) : "r"(nw), "0"(old) : "memory"); return prev == old; }
static long add3(long a, long b) { __asm__("addq %[in], %[acc]" : [acc] "+r"(a) : [in] "r"(b) : "cc"); return a; }
static int pop(unsigned long x) { long r; __asm__("popcntq %1, %0" : "=r"(r) : "rm"(x)); return (int)r; }
static unsigned bswap(unsigned x) { __asm__("bswap %k0" : "=r"(x) : "0"(x)); return x; }
static int bsf(int x) { int r; asm("bsfl %1, %0" : "=r"(r) : "r"(x)); return r; }
static unsigned imm(unsigned x) { __asm__("addl $0x12345678, %0" : "+r"(x)); return x; }
static void pause_(void) { __asm__ __volatile__("pause" ::: "memory"); __asm__("pause"); __asm__("nop"); __asm__ volatile("mfence" : : : "memory"); }
static unsigned long clob(unsigned long a, unsigned long b) {
    unsigned long r;
    __asm__ volatile("movq %1, %%rax\n\tmulq %2\n\taddq %%rdx, %%rax\n\tmovq %%rax, %0" : "=r"(r) : "r"(a), "r"(b) : "rax", "rdx", "cc");
    return r;
}
int main(void) {
    unsigned long t0 = rdtsc(), t1 = rdtsc();
    int v = 10; int old = atomic_add(&v, 5);
    long w = 7; int ok1 = cas(&w, 7, 9), ok2 = cas(&w, 7, 11);
    pause_();
    long arr[3] = {1, 2, 3}; int i = 0; __asm__("incq %0" : "+m"(arr[i++]));
    printf("%d %d %d %d %d %ld\n", t1 >= t0, old, v, ok1, ok2, w);
    printf("%ld %d %x %d %u\n", add3(3, 4), pop(0xff00ff), bswap(0x11223344), bsf(64), imm(1));
    printf("%lu %d %ld %ld %ld\n", clob(1234567890123UL, 9876543210987UL), i, arr[0], arr[1], arr[2]);
    return 0;
}
