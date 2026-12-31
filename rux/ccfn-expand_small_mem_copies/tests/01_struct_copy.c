extern void sink(void *);
struct S { long a; long b; int c; };
void f(struct S *d, struct S *s) {
    struct S t = *s;
    t.c = 5;
    *d = t;
    sink(d);
}
int main(void) { struct S x = {1, 2, 3}, y = {0, 0, 0}; f(&y, &x); return (int)y.a; }
