extern void sink(void *);
struct N { int a; int b; int c; int d; };
int f(struct N *s) {
    struct N t = *s;
    sink(&t);
    return ((char *)&t)[3] + (int)((short *)&t)[1];
}
int main(void) { struct N x = {1, 2, 3, 4}; return f(&x); }
