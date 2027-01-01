#include <algorithm>
#include <cstdio>
template <class F> void each(int n, F f) {
    for (int i = 0; i < n; i++)
        f(i);
}
struct P {
    int v;
};
int main() {
    auto add = [](auto a, auto b) { return a + b; };
    printf("%d %.1f\n", add(1, 2), add(1.5, 2.0));
    int k = 10;
    auto f = [&k](const auto &x) {
        k++;
        return x + k;
    };
    printf("%d", f(1));
    printf(" %.1f", f(0.5));
    int r = f(2);
    printf(" %d %d\n", r, k);
    int s = 0;
    each(4, [&](auto i) { s += i; });
    printf("%d ", s);
    auto p = [](auto x) { printf("[%d]", (int)x); };
    each(2, p);
    p(2.5);
    p('a');
    p(2);
    int v[] = {5, 1, 4};
    P ps[] = {{3}, {1}, {2}};
    auto gt = [](auto a, auto b) { return a > b; };
    std::sort(v, v + 3, gt);
    std::sort(ps, ps + 3, [](const auto &x, const auto &y) { return x.v < y.v; });
    printf(" %d%d%d %d %d%d%d", v[0], v[1], v[2], (int)gt(1.0, 2.0), ps[0].v, ps[1].v, ps[2].v);
    const char *names[] = {"b", "a"};
    auto len = [](const auto &s) {
        int n = 0;
        while (s[n])
            n++;
        return n;
    };
    printf(" %d%d\n", len(names[0]), len("xyz"));
    return 0;
}
