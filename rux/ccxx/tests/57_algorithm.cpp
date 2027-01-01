#include <algorithm>
#include <cstdio>
#include <numeric>
#include <utility>
using namespace std;
struct A {
    int v;
    A(int v) : v(v) {}
    A(A &&o) : v(o.v) { o.v = 0; }
};
int main() {
    int a = 1, b = 2;
    swap(a, b);
    printf("%d%d\n", a, b);
    int v[] = {3, 1, 2, 5, 4};
    sort(v, v + 5);
    for (int x : v)
        printf("%d", x);
    sort(v, v + 5, [](int a, int b) { return a > b; });
    int k = 2;
    printf(" %d%d%d%d%d", v[0], v[1], v[2], v[3], v[4]);
    sort(v, v + 5, [k](int a, int b) { return a % k != b % k ? a % k < b % k : a < b; });
    printf(" %d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    printf("%d %d %d %d\n", (int)(find(v, v + 5, 3) - v), (int)count(v, v + 5, 5), max(v[0], v[1]), min(7, 2));
    reverse(v, v + 5);
    printf("%d%d%d\n", v[0], *max_element(v, v + 5), *min_element(v, v + 5));
    sort(v, v + 5);
    printf("%d %d %d\n", (int)binary_search(v, v + 5, 3), (int)(lower_bound(v, v + 5, 3) - v),
           (int)(upper_bound(v, v + 5, 3) - v));
    int w[5];
    fill(w, w + 5, 7);
    copy(v, v + 3, w);
    printf("%d %d\n", accumulate(w, w + 5, 0), (int)count_if(w, w + 5, [](int x) { return x > 2; }));
    iota(w, w + 5, 10);
    printf("%d %d\n", w[4], (int)(find_if(w, w + 5, [](int x) { return x > 11; }) - w));
    std::pair<int, double> p{1, 2.5};
    auto q = std::make_pair(3, 4);
    printf("%d %.1f %d %d\n", p.first, p.second, q.second, (int)(q < std::make_pair(3, 5)));
    A x(3);
    A y(std::move(x));
    printf("%d%d\n", x.v, y.v);
    return 0;
}
