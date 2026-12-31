#include <stdio.h>
struct S { int n; S(int v):n(v){ printf("+%d ", n); } ~S(){ printf("~%d ", n); } };
int main() {
    S a(1);
    auto f = [](int x) { if (x > 0) { S t(x + 10); return t.n; } return 0; };
    S b(2);
    auto g = [&](int x) { S u(x); return u.n + a.n + b.n; };
    printf("f%d g%d f%d | ", f(1), g(5), f(0));
    return 0;
}
