extern void sink(void *);
typedef long v2 __attribute__((vector_size(16)));
void f(v2 *d, v2 *s) {
    v2 t = *s;
    *d = t;
    sink(d);
}
int main(void) { v2 x = {1, 2}, y = {0, 0}; f(&y, &x); return 0; }
