extern void sink(void *);
struct __attribute__((aligned(16))) A { unsigned char v[20]; };
void f(struct A *d, struct A *s) {
    struct A t = *s;
    *d = t;
    sink(d);
}
int main(void) { struct A x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
