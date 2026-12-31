#include <stdio.h>
struct S { int x; operator int() const { return x + 3; } };
struct D { double v; explicit operator double() const { return v; } explicit operator bool() const { return v > 0; } };
struct N { char name[4]; operator const char *() const { return name; } };
struct R { char name[8]; int v; };
template <class T> struct Box { T v; };
template <class T> using B = Box<T>;
template <class T> using BP = B<T *>;
enum class Color : unsigned char { Red, Green = 5 };
void f(int v) { printf("f%d ", v); }
int len(const char *s) { int k = 0; while (s[k]) k++; return k; }
int main() {
    S s{4};
    int w = s;
    f(s);
    printf("%d %d %d %d %d\n", (int)s, s + 1, static_cast<int>(s), w, s * 2 < 20);
    D d{2.5};
    if (d) printf("%.2f ", static_cast<double>(d) * 2);
    N n{"abc"};
    const char *p = n;
    printf("%d %s %d\n", !d, p, len(n));
    R r[] = {{"ab", 1}, {"cde", 2}};
    char m[2][4] = {"xy", "z"};
    for (auto &e : r) printf("%s=%d ", e.name, e.v);
    int x = 4;
    B<int> a{2};
    BP<int> b{&x};
    Box<B<double>> c{{1.5}};
    printf("%s%s %d %d %.1f\n", m[0], m[1], a.v, *b.v, c.v.v);
    Color col = Color::Green;
    printf("%d %zu\n", static_cast<int>(col), sizeof(Color));
    return 0;
}
