extern void sink(void *);
typedef long v4 __attribute__((vector_size(32)));
long f(v4 *s) {
    v4 t = *s;
    sink(&t);
    return t[3];
}
int main(void) { v4 x = {1, 2, 3, 4}; return (int)f(&x); }
