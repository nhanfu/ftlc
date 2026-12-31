extern void sink(void *);
struct B { unsigned char v[10]; };
void f(struct B *d, struct B *s) {
    struct B t = *s;
    d->v[0] = t.v[9];
    sink(d);
}
int main(void) { struct B x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
