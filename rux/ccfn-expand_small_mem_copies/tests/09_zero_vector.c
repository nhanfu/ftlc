extern void sink(void *);
struct __attribute__((aligned(16))) V { long a; long b; };
void f(struct V *d) {
    struct V t;
    t.a = 0;
    t.b = 0;
    *d = t;
    sink(d);
}
int main(void) { struct V y = {1, 2}; f(&y); return (int)y.a; }
