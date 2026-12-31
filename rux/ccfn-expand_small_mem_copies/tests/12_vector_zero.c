extern void sink(void *);
typedef long v2 __attribute__((vector_size(16)));
void f(v2 *d, long a) {
    union { long l[2]; v2 v; } t;
    t.l[0] = 0;
    t.l[1] = 0;
    *d = t.v;
    sink(d);
}
int main(void) { v2 y = {1, 2}; f(&y, 3); return 0; }
