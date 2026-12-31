extern void sink(void *);
typedef int v4 __attribute__((vector_size(16)));
void f(v4 *d, int a) {
    v4 t = {0, 0, 0, 0};
    t[0] = a;
    *d = t;
    sink(d);
}
int main(void) { v4 y = {1, 2, 3, 4}; f(&y, 3); return 0; }
