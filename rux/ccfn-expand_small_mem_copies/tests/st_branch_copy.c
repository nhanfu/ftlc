extern void sink(void *);
struct BR { long a; long b; };
long f(struct BR *s, int c) {
    struct BR t;
    if (c) {
        t = *s;
    } else {
        t.a = 7;
        t.b = 8;
    }
    sink(&t);
    return t.a + t.b;
}
int main(void) { struct BR x = {1, 2}; return (int)f(&x, 1); }
