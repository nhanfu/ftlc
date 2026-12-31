extern void sink(void *);
struct F { float a; float b; };
float f(struct F *s) {
    struct F t = *s;
    sink(&t);
    return t.b;
}
int main(void) { struct F x = {1.0f, 2.0f}; return (int)f(&x); }
