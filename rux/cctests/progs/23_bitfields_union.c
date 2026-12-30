#include <stdio.h>
#include <string.h>
struct flags {
    unsigned a : 3;
    unsigned b : 5;
    int c : 4;
    unsigned char d;
};
union pun {
    float f;
    unsigned u;
    unsigned char bytes[4];
};
int main(void) {
    struct flags fl = {5, 17, -3, 200};
    printf("%u %u %d %u\n", fl.a, fl.b, fl.c, fl.d);
    fl.a = 9;
    fl.c = 7;
    printf("%u %d\n", fl.a, fl.c);
    union pun p;
    p.f = 1.0f;
    printf("%08x %u\n", p.u, (unsigned)p.bytes[3]);
    printf("%zu\n", sizeof(struct flags) >= 4 ? (size_t)1 : (size_t)0);
    return 0;
}
