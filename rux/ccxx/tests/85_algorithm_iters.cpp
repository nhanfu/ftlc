#include <algorithm>
#include <cstdio>
#include <list>
#include <numeric>
#include <set>
#include <string>
#include <vector>
struct R { int k; int id; };
static void show(const std::vector<int> &v) {
    for (int x : v)
        printf("%d ", x);
    printf("\n");
}
int main() {
    std::vector<int> v;
    for (int i = 0; i < 60; i++)
        v.push_back((i * 37 + 11) % 53);
    std::vector<int> a = v, b = v, c = v;
    std::sort(a.begin(), a.end());
    show(a);
    std::partial_sort(b.begin(), b.begin() + 10, b.end());
    show(b);
    std::nth_element(c.begin(), c.begin() + 30, c.end());
    show(c);
    auto p = std::partition(c.begin(), c.end(), [](int x) { return x % 3 == 0; });
    printf("%d\n", (int)(p - c.begin()));
    show(c);
    std::rotate(c.begin(), c.begin() + 7, c.end());
    show(c);
    std::vector<R> rs;
    for (int i = 0; i < 40; i++)
        rs.push_back(R{(i * 7) % 5, i});
    std::stable_sort(rs.begin(), rs.end(), [](const R &x, const R &y) { return x.k < y.k; });
    for (auto &r : rs)
        printf("%d:%d ", r.k, r.id);
    printf("\n");
    std::set<int> s(a.begin(), a.end());
    printf("%d %d\n", (int)s.size(), (int)std::count_if(s.begin(), s.end(), [](int x) { return x > 20; }));
    std::list<std::string> l = {"x", "y", "z"};
    printf("%d %s\n", (int)(std::find(l.begin(), l.end(), "y") != l.end()), std::accumulate(l.begin(), l.end(), std::string("-")).c_str());
    std::vector<int> d(5), sums(5);
    std::iota(d.begin(), d.end(), 1);
    std::partial_sum(d.begin(), d.end(), sums.begin());
    show(sums);
    printf("%d %d %d\n", std::gcd(84, 36), std::lcm(4, 6), std::inner_product(d.begin(), d.end(), sums.begin(), 0));
    auto mm = std::minmax_element(v.begin(), v.end());
    printf("%d %d %d\n", *mm.first, *mm.second, (int)std::is_sorted(a.begin(), a.end()));
}
