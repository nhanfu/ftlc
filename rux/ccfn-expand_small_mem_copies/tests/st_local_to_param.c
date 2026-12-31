extern void sink(void *);
struct LP { long a; long b; long c; };
void f(struct LP *d) {
    struct LP t;
    t.a = 1;
    t.b = 2;
    t.c = 3;
    *d = t;
    sink(d);
}
int main(void) { struct LP y = {0, 0, 0}; f(&y); return (int)y.c; }
