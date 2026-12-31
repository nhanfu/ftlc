extern void sink(void *);
struct B { unsigned char v[33]; };
void f(struct B *d, struct B *s) {
    struct B t = *s;
    d->v[0] = t.v[32];
    sink(d);
}
int main(void) { struct B x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
