extern void sink(void *);
typedef long v2 __attribute__((vector_size(16)));
v2 f(v2 *s) {
    union { long l[2]; v2 v; } t;
    t.l[0] = 0;
    t.l[1] = 0;
    v2 u = *s;
    t.v = u;
    sink(&t);
    return t.v;
}
int main(void) { v2 x = {1, 2}; f(&x); return 0; }
