extern void sink(void *);
struct Q { int a; int b; int c; int d; int e; int f2; };
void f(struct Q *d, struct Q *s) {
    struct Q t = *s;
    d->a = t.a;
    sink(&t);
}
int main(void) { struct Q x = {1, 2, 3, 4, 5, 6}, y; f(&y, &x); return y.a; }
