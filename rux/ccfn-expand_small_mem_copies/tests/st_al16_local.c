extern void sink(void *);
struct __attribute__((aligned(16))) A { long v[3]; };
long f(struct A *s) {
    struct A t = *s;
    sink(&t);
    return t.v[2];
}
int main(void) { struct A x = {{1, 2, 3}}; return (int)f(&x); }
