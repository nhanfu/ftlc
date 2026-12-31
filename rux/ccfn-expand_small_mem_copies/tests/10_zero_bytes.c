extern void sink(void *);
struct __attribute__((aligned(16))) W { char c[16]; };
void f(struct W *d, char k) {
    struct W t;
    for (int i = 0; i < 16; i++) t.c[i] = 0;
    t.c[3] = k;
    *d = t;
    sink(d);
}
int main(void) { struct W y = {{1}}; f(&y, 2); return (int)y.c[0]; }
