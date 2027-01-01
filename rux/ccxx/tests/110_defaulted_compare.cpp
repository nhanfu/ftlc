// defaulted operator<=>, designated initializers and braced lists as constructor arguments
#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct P {
    int x;
    std::string s;
    double d;
    auto operator<=>(const P &) const = default;
};

struct Q {
    int x = 7;
    int y;
    int z = 3;
    std::string s;
};

struct Pt {
    int x, y;
};

struct Bag {
    int n;
    std::vector<int> v;
    Bag(int n, const std::vector<int> &v) : n(n), v(v) {}
};

static void show(const Bag &b) { printf("%d:%d ", b.n, (int)b.v.size()); }
static void out(const Q &q) { printf("%d%d%d%s ", q.x, q.y, q.z, q.s.c_str()); }

int main() {
    std::vector<P> v{{2, "b", 1}, {1, "z", 2}, {2, "a", 3}, {1, "z", 1}};
    std::sort(v.begin(), v.end());
    for (auto &p : v) printf("%d%s%g ", p.x, p.s.c_str(), p.d);
    printf("\n%d%d%d%d%d%d\n", v[0] == v[1], v[0] != v[1], v[0] < v[1], v[0] > v[1], v[0] <= v[0], v[1] >= v[2]);
    std::set<P> st(v.begin(), v.end());
    printf("%d %s\n", (int)st.size(), std::max(v[0], v[3]).s.c_str());

    Pt a{.x = 1, .y = 2};
    Pt b = {.y = 5};
    printf("%d %d %d\n", a.x + a.y, b.x, b.y);
    Q q{.y = 2, .s = "k"};
    out(q);
    Q r{1, 2, 3, "z"};
    out(r);
    std::string w = "w";
    Q t{.s = w + "x"};
    out(t);
    out({.z = 9});
    printf("\n");

    Bag g(1, {1, 2});
    Bag h{2, {}};
    show(g);
    show(h);
    show({3, {4, 5, 6}});
    std::vector<Bag> bags{{4, {1}}, {5, {1, 2, 3, 4}}};
    for (auto &k : bags) show(k);
    std::pair<std::string, std::vector<int>> pr{"a", {1, 2}};
    std::map<std::string, std::vector<int>> m{{"b", {1}}, {"c", {2, 3}}};
    printf("%d", (int)pr.second.size());
    for (auto &[key, val] : m) printf(" %s%d", key.c_str(), (int)val.size());
    printf("\n");
}
