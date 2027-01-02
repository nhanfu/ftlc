#include <cstdio>
struct S {
    int v;
    S() : v(0) {}
    template <class F> S &operator=(F f) {
        v = f() + 100;
        return *this;
    }
};
static int three() { return 3; }
int main() {
    S s;
    s = three;
    printf("%d\n", s.v);
}
