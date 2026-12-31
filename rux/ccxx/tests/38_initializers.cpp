#include <stdio.h>
struct S {
    int n;
    virtual int get() { return n; }
    S(int v) : n{v} { printf("A"); }
    S() : S(5) { printf("B "); }
};
struct R {
    int w;
    int *p;
    char c;
    R(int w) : w{w}, p{}, c() {}
};
int main() {
    S a;
    R r(2);
    printf("%d %d %d %d\n", a.get(), r.w, r.p == nullptr, r.c);
    return 0;
}
