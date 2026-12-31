extern void sink(void *);
struct P { int a; int b; short c; char d; };
void f(int a, int b) {
    struct P p = { a, b, 7, 9 };
    struct P q;
    q = p;
    sink(&q);
}
int main(void) { f(1, 2); return 0; }
