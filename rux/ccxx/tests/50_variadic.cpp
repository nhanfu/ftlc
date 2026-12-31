#include <stdio.h>
int sum(int a) { return a; }
template <class T, class... R> int sum(T a, R... r) { return a + sum(r...); }
template <class... A> int add(A... a) { return (a + ... + 0); }
template <class... A> int count(A...) { return sizeof...(A); }
template <class... A> void all(const char *f, A... a) { printf(f, a...); }
template <class... A> int first(int x, A &&...a) {
    int v[] = {x, a...};
    return v[0] + v[sizeof...(A)];
}
template <class... A> void show(const A &...a) { ((printf("%d;", a)), ...); }
void p1(int x) { printf("i%d ", x); }
void p1(double d) { printf("d%.1f ", d); }
template <class... A> void each(A... a) {
    (p1(a), ...);
    printf("\n");
}
void print() { printf("."); }
void out(int v) { printf("%d,", v); }
void out(const char *s) { printf("%s,", s); }
template <class T, class... R> void print(const T &a, R... r) {
    out(a);
    print(r...);
}
int main() {
    printf("%d %d %d %d %d %d\n", sum(1, 2, 3), sum(1, 2), add(1, 2, 3), add(), count(1, 2.0, "x"), count());
    all("%d %s ", 1, "x");
    printf("%d\n", first(5, 6, 7));
    show(1, 2, 3);
    each(1, 2.5, 3);
    print(1, 2, "x", 3);
    printf("\n");
    return 0;
}
