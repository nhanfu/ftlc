#include <stdio.h>
struct T {
    int n;
    T(int v = 0) : n(v) { printf("+%d ", n); }
    T(const T &o) : n(o.n) { printf("copy "); }
    T(T &&o) : n(o.n) { printf("move "); }
    ~T() { printf("~%d ", n); }
};
T make(int v) { T t(v); t.n++; return t; }
T pick(int v) { T a(v); T b(v + 1); if (v > 0) return a; return b; }
T early(int v) { T r; if (v < 0) { r.n = -v; return r; } r.n = v; return r; }
T asg() { T x = T(8); return x; }
int main() {
    { T a = make(1); printf("| %d ", a.n); }
    { T b = pick(1); printf("| %d ", b.n); }
    { T c = early(-4); printf("| %d ", c.n); }
    { T d = asg(); printf("| %d ", d.n); }
    make(20);
    printf("| %d ", make(3).n);
    T(5);
    printf("| ");
    for (int i = 0; i < 2; i++) make(i);
    printf("end\n");
    return 0;
}
