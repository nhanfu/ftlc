extern void sink(void *);
struct F { float a; float b; float c; float d; };
void f(struct F *d, struct F *s) {
    struct F t = *s;
    d->a = t.a * 2.0f;
    *d = t;
    sink(d);
}
int main(void) { struct F x = {1, 2, 3, 4}, y = {0, 0, 0, 0}; f(&y, &x); return (int)y.a; }
