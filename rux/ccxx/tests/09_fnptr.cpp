#include <stdio.h>
#include <stdlib.h>

typedef int (*binop)(int, int);
using unop = double (*)(double);

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
double half(double x) { return x / 2; }
void hello(int n) { printf("hello %d\n", n); }

binop table[3] = {add, sub, mul};
void (*greet)(int) = hello;

struct Op {
    const char *name;
    binop f;
    int run(int a, int b) const { return f(a, b); }
};

int apply(int (*f)(int, int), int a, int b) { return f(a, b); }
double twice(unop f, double x) { return f(f(x)); }
void step(int &n) { n += 3; }
void each(void (*f)(int &), int &n) { f(n); f(n); }

namespace m {
    int neg(int a, int b) { return -a - b; }
}

int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main() {
    for (int i = 0; i < 3; ++i) printf("%d ", table[i](7, 3));
    printf("\n");
    binop f = add;
    binop g = &sub;
    printf("%d %d %d\n", f(2, 3), (*g)(10, 4), apply(mul, 6, 7));
    f = m::neg;
    printf("%d %d\n", f(1, 2), f == add ? 1 : 0);
    unop h = half;
    printf("%.3f %.3f\n", h(5), twice(half, 10));
    greet(4);
    Op ops[2] = {{"add", add}, {"mul", mul}};
    for (auto &o : ops) printf("%s %d %d\n", o.name, o.f(4, 5), o.run(2, 3));
    int n = 0;
    each(step, n);
    printf("%d\n", n);
    int v[5] = {4, 1, 5, 2, 3};
    qsort(v, 5, sizeof(int), cmp);
    printf("%d %d %d %d %d\n", v[0], v[1], v[2], v[3], v[4]);
    binop none = nullptr;
    printf("%d\n", none ? 1 : 0);
    return 0;
}
