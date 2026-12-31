extern void sink(void *);
struct P { long x; long y; };
void f(struct P *d, struct P *s, int n) {
    for (int i = 0; i < n; i++) {
        struct P t = s[i];
        d[i] = t;
    }
    sink(d);
}
int main(void) { struct P a[4] = {{1, 2}, {3, 4}}, b[4]; f(b, a, 4); return (int)b[1].x; }
