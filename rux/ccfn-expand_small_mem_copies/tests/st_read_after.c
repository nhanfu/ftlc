extern void sink(void *);
struct R { long a; long b; };
long f(struct R *s) {
    struct R t;
    __builtin_memcpy(&t, s, sizeof t);
    sink(&t);
    return t.b;
}
int main(void) { struct R x = {1, 2}; return (int)f(&x); }
