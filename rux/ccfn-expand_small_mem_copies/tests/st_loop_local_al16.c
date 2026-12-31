extern void sink(void *);
struct __attribute__((aligned(16))) LA { long v[4]; };
long f(struct LA *s, int n) {
    long acc = 0;
    for (int i = 0; i < n; i++) {
        struct LA t = *s;
        acc += t.v[i & 3];
        sink(&t);
    }
    return acc;
}
int main(void) { struct LA x = {{1, 2, 3, 4}}; return (int)f(&x, 4); }
