extern void sink(void *);
struct F { float x, y, z, w; };
void f(struct F *d, struct F *s) {
    struct F t = *s;
    t.x = t.x * 2.0f;
    *d = t;
    sink(d);
}
int main(void) { struct F a = {1, 2, 3, 4}, b = {0, 0, 0, 0}; f(&b, &a); return (int)b.x; }
