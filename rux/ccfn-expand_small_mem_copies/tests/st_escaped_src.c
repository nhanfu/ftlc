extern void sink(void *);
struct E { long a; long b; };
long f(struct E *s) {
    struct E t;
    sink(s);
    t = *s;
    return t.a + t.b;
}
int main(void) { struct E x = {1, 2}; return (int)f(&x); }
