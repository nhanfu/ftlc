/* reduced from a random program: a 32-bit compare of a spilled, sign-extended value */
#include <stdio.h>
static unsigned gsink;
struct S { int a; unsigned char b; long long c; short d; unsigned e; };
short ga0[16] = {4106306539733210711ULL, 8, 0x7fffffff, 3275537351U, 13615488870868582187ULL, 0x7fffffff, 0x7fffffff, (1)};
static short ga1[8] = {0x7fffffff, 0x7fffffff, 146245894U, 2, (1), 2};
struct S gs0 = {1, 2, 3, 4, 5};
struct S gs1;
static char f0(char p0, unsigned p1, short p2) {
    signed char v0 = (1);
    return (1);
}
static unsigned short f1(unsigned p0, signed char p1, unsigned char p2) {
    long v0 = (1);
    unsigned v1 = (1);
    int v2 = ga0[(unsigned)(1) % 16];
    unsigned long long v3 = (1);
    unsigned v4 = (1);
    char la[8] = {28, 255, 12, 3819611497U, 11};
    struct S ls = gs0;
    unsigned long pt = (1);
    unsigned long *pp = (1) ? &pt : &pt;
    for (int i13 = 0; i13 < 16; i13++) {
        p1 ^= (p2);
        { int g14 = 0;
        g14_top:;
            switch ((unsigned)((((unsigned short)(gs0.e)) % 1000) ? (3848166185U) : (gs0.a)) % 5) {
            case 0:
                break;
            default:
                p1 = ((double)(1) * 0.25);
            }
        if (++g14 < 3 && !((double)(1) * 1.5)) goto g14_top; }
    }
        p2 = ((p0) != (p1));
    gsink = gsink * 31u + (unsigned)((unsigned long long)p0 ^ (unsigned long long)p1 ^ (unsigned long long)p2 ^ (unsigned long long)v0 ^ (unsigned long long)v1 ^ (unsigned long long)v2 ^ (unsigned long long)v3 ^ (unsigned long long)v4 ^ (unsigned long long)la[0] ^ (unsigned long long)la[1] ^ (unsigned long long)la[2] ^ (unsigned long long)la[3] ^ (unsigned long long)la[4] ^ (unsigned long long)la[5] ^ (unsigned long long)la[6] ^ (unsigned long long)la[7] ^ (unsigned long long)*pp ^ (unsigned long long)gs0.a ^ (unsigned long long)gs0.b ^ (unsigned long long)gs0.c ^ (unsigned long long)gs0.d ^ (unsigned long long)gs0.e ^ (unsigned long long)gs1.a ^ (unsigned long long)gs1.b ^ (unsigned long long)gs1.c ^ (unsigned long long)gs1.d ^ (unsigned long long)gs1.e ^ (unsigned long long)ls.a ^ (unsigned long long)ls.b ^ (unsigned long long)ls.c ^ (unsigned long long)ls.d ^ (unsigned long long)ls.e);
    return (1);
}
static char f3(char p0) {
    unsigned long long v0 = (1);
    short v1 = p0;
    unsigned long v2 = (1);
    unsigned short (*fp)(unsigned, signed char, unsigned char) = (1) ? f1 : f1;
    gsink += (unsigned)(fp(v1, p0, 11), v2, fp(v2, v1, v2));
    return p0;
}
int main(void) {
    printf("%llu\n", (unsigned long long)f3(3647408520U));
    printf("%u\n", gsink);
}