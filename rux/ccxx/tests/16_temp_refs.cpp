#include <stdio.h>
struct S { int n; S(int v):n(v){ printf("+%d ", n); } ~S(){ printf("~%d ", n); } };
S f(int v){ return S(v); }
void g(const S &s){ printf("g%d ", s.n); }
int h(const S &s){ return s.n; }
int main() {
    g(f(1)); printf("| ");
    for (int i = 0; i < 2; i++) g(f(2 + i)); printf("| ");
    int v = h(f(5)); printf("v%d | ", v);
    const S &r = f(6); printf("r%d | ", r.n);
    printf("h%d ", h(f(7)) + h(f(8))); printf("| end ");
    return 0;
}
