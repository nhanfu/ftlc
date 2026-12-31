extern void sink(void *);
typedef long v2 __attribute__((vector_size(16)));
v2 f(v2 *s) {
    union { char c[16]; v2 v; } t;
    t.c[0] = 0;
    t.c[1] = 0;
    t.c[2] = 0;
    t.c[3] = 0;
    t.c[4] = 0;
    t.c[5] = 0;
    t.c[6] = 0;
    t.c[7] = 0;
    t.c[8] = 0;
    t.c[9] = 0;
    t.c[10] = 0;
    t.c[11] = 0;
    t.c[12] = 0;
    t.c[13] = 0;
    t.c[14] = 0;
    t.c[15] = 0;
    sink(&t);
    return t.v + *s;
}
int main(void) { v2 x = {1, 2}; f(&x); return 0; }
