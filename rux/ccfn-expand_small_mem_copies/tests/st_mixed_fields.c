extern void sink(void *);
struct M { char a; short b; int c; float d; double e; };
double f(struct M *s) {
    struct M t = *s;
    sink(&t);
    return t.e + t.d;
}
int main(void) { struct M x = {1, 2, 3, 4.0f, 5.0}; return (int)f(&x); }
