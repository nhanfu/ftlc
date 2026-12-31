extern void sink(void *);
struct C { long a; long b; };
long f(struct C *s) {
    struct C t = *s;
    struct C u = t;
    struct C w = u;
    sink(&w);
    return w.b;
}
int main(void) { struct C x = {1, 2}; return (int)f(&x); }
