#include <stdio.h>

static_assert(sizeof(int) == 4, "int is four bytes");

struct It {
    int v;
    bool operator!=(const It &o) const { return v != o.v; }
    It &operator++() { ++v; return *this; }
    int operator*() const { return v; }
};
struct Range {
    int a, b;
    It begin() const { return {a}; }
    It end() const { return {b}; }
};

struct Vec {
    int d[8] = {1, 2, 3};
    int n = 3;
    static_assert(8 > 3);
    int &at(int i) { printf("nc "); return d[i]; }
    const int &at(int i) const { printf("c "); return d[i]; }
    int *begin() { return d; }
    int *end() { return d + n; }
    const int *begin() const { return d; }
    const int *end() const { return d + n; }
    int sum() const { int s = 0; for (int x : *this) s += x; return s + at(0); }
    void push(int x) { d[n++] = x; }
    bool operator==(const Vec &o) const { return n == o.n; }
    bool operator!=(const Vec &o) const { return !(*this == o); }
};

int second(const Vec &v) { return v.at(1); }

struct P { int a, b; };

int main() {
    Range r{2, 6};
    for (int x : r) printf("%d ", x);
    printf("\n");

    Vec v;
    const Vec w;
    v.at(0) = 10;
    v.push(4);
    for (int &x : v) x += 1;
    int s = second(v);
    int t = v.sum();
    int u = w.sum();
    printf("\n%d %d %d %d %d %d\n", s, t, u, v == w, v != w, w.at(2));

    int *a = new int[4]{1, 2, 3};
    P *p = new P{4, 5};
    int *q = new int{7};
    printf("%d %d %d %d %d %d\n", a[0], a[2], a[3], p->a, p->b, *q);
    delete[] a;
    delete p;
    delete q;

    const char *msg = "two " "parts";
    printf("%s %s\n", msg, "and " "three " "more");
    return 0;
}
