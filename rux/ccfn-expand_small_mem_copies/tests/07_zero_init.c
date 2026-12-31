extern void sink(void *);
struct Z { long a; long b; };
void f(void) {
    struct Z z = {0, 0};
    struct Z w = z;
    sink(&w);
}
int main(void) { f(); return 0; }
