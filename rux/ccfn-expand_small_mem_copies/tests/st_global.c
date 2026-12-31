extern void sink(void *);
struct G { long a; long b; };
struct G gdst, gsrc = {3, 4};
void f(void) {
    struct G t = gsrc;
    gdst = t;
    sink(&gdst);
}
int main(void) { f(); return (int)gdst.a; }
