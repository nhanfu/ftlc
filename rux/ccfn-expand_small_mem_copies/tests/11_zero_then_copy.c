extern void sink(void *);
struct __attribute__((aligned(16))) Z { long a; long b; int c; };
void f(struct Z *d, struct Z *s) {
    struct Z t = *s;
    t.a = 0;
    t.b = 0;
    *d = t;
    sink(&t);
}
int main(void) { struct Z x = {1, 2, 3}, y = {0, 0, 0}; f(&y, &x); return (int)y.a; }
