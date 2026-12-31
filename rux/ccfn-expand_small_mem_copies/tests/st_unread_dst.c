extern void sink(void *);
struct U { long a; long b; long c; long d; };
long f(struct U *s) {
    struct U t = *s;
    sink(&t);
    return t.a;
}
int main(void) { struct U x = {1, 2, 3, 4}; return (int)f(&x); }
