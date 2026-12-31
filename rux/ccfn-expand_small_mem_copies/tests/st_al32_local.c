extern void sink(void *);
struct __attribute__((aligned(32))) A { long v[4]; };
long f(struct A *s) {
    struct A t = *s;
    sink(&t);
    return t.v[3];
}
int main(void) { struct A x = {{1, 2, 3, 4}}; return (int)f(&x); }
