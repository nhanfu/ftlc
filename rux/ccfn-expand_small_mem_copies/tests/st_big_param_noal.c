extern void sink(void *);
struct BP { long v[6]; };
void f(struct BP *d, struct BP *s) {
    struct BP t = *s;
    *d = t;
    sink(d);
}
int main(void) { struct BP x = {{1}}, y = {{0}}; f(&y, &x); return (int)y.v[0]; }
