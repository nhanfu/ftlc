extern void sink(void *);
struct In { long p; long q; };
struct Out { int h; struct In in; char c; };
long f(struct Out *s) {
    struct Out t = *s;
    struct In u = t.in;
    sink(&u);
    return u.q + t.c;
}
int main(void) { struct Out x = {1, {2, 3}, 4}; return (int)f(&x); }
