extern void sink(void *);
struct __attribute__((aligned(64))) A { long v[8]; };
long f(struct A *s) {
    struct A t = *s;
    sink(&t);
    return t.v[7];
}
int main(void) { struct A x = {{1, 2, 3, 4, 5, 6, 7, 8}}; return (int)f(&x); }
