extern void sink(void *);
struct __attribute__((aligned(16))) Z { long a; long b; };
long f(struct Z *s) {
    struct Z t;
    t.a = 0;
    t.b = 0;
    struct Z u = *s;
    t = u;
    sink(&t);
    return t.a;
}
int main(void) { struct Z x = {1, 2}; return (int)f(&x); }
