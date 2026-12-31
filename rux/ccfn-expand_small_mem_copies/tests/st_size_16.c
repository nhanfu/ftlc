extern void sink(void *);
struct B { unsigned char v[16]; };
void f(struct B *d, struct B *s) {
    struct B t = *s;
    *d = t;
    sink(d);
}
int main(void) { struct B x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
