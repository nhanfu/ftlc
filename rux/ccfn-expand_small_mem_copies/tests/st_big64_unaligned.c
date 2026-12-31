extern void sink(void *);
struct L { long v[8]; };
void f(struct L *d, struct L *s) {
    struct L t = *s;
    d->v[0] = t.v[0];
    sink(d);
}
int main(void) { struct L x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
