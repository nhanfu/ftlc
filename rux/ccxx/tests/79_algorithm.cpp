#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>
struct R { int score; char name; };
struct L { int v; L(int v) : v(v) {} L(const L &o) : v(o.v) { printf("C"); } L &operator=(const L &o) { v = o.v; printf("="); return *this; } };
static void show(const std::vector<int> &v) { for (int x : v) printf("%d,", x); printf("\n"); }
int main() {
    std::vector<int> v = {5, 2, 8, 2, 9, 1, 5, 5};
    std::sort(v.begin(), v.end());
    show(v);
    std::sort(v.begin(), v.end(), std::greater<int>());
    show(v);
    std::vector<R> r;
    for (int i = 0; i < 40; i++)
        r.push_back({i * 7 % 5, (char)('a' + i % 26)});
    std::sort(r.begin(), r.end(), [](const R &a, const R &b) { return a.score < b.score; });
    for (auto &x : r)
        printf("%d%c ", x.score, x.name);
    printf("\n");
    v.erase(std::unique(v.begin(), v.end()), v.end());
    show(v);
    printf("%d %d %d\n", std::max(3, 9), std::min(3, 9), std::clamp(12, 0, 10));
    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }), v.end());
    show(v);
    int p[3] = {1, 2, 3};
    do {
        printf("%d%d%d ", p[0], p[1], p[2]);
    } while (std::next_permutation(p, p + 3));
    printf("\n%d %d\n", std::all_of(v.begin(), v.end(), [](int x) { return x > 0; }), std::any_of(v.begin(), v.end(), [](int x) { return x > 8; }));
}
struct G {
    int k;
    bool operator()(int a, int b) const { return a > b; }
};
struct Holder {
    G pick;
};
static int extremes() {
    int a = 4;
    Holder h = Holder();
    int e[3] = {1, 2};
    printf("%d %d %d %d %d\n", std::max({3, 9, 2}), std::min({a, 9, std::max(1, 2)}), std::max({a}), h.pick(2, 1), e[2]);
    return 0;
}
static int more = extremes();
