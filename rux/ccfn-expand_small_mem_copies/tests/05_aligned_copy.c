extern void sink(void *);
struct __attribute__((aligned(16))) V { long a; long b; };
void f(struct V *d, struct V *s) {
    struct V t = *s;
    *d = t;
    sink(d);
}
int main(void) { struct V x = {1, 2}, y = {0, 0}; f(&y, &x); return (int)y.a; }
