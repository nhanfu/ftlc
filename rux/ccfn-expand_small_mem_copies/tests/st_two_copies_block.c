extern void sink(void *);
struct T { long a; long b; long c; long d; };
long f(struct T *s, struct T *r) {
    struct T t = *s;
    struct T u = *r;
    t.a = u.b;
    sink(&t);
    sink(&u);
    return t.a + u.c;
}
int main(void) { struct T x = {1, 2, 3, 4}, y = {5, 6, 7, 8}; return (int)f(&x, &y); }
