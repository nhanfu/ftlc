// wrong code: `b = three` must make an S and move it in, not call operator=(const void *)
#include <cstdio>
struct S {
    int v;
    S() : v(0) {}
    S(const void *) : v(1) {}
    template <class F> S(F f) : v(f() + 100) {}
    S(S &&o) : v(o.v) {}
    S &operator=(S &&o) {
        v = o.v;
        return *this;
    }
    S &operator=(const void *) {
        v = 2;
        return *this;
    }
};
static int three() { return 3; }
int main() {
    S b;
    b = three;
    printf("%d\n", b.v);
}
