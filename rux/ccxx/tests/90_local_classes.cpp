#include <cstdio>
template <class T> T sum(const T *p, int n) {
    struct Acc { T total; void add(T x) { total += x; } };
    Acc a{0};
    for (int i = 0; i < n; i++)
        a.add(p[i]);
    return a.total;
}
int main() {
    int x[] = {1, 2, 3};
    double y[] = {1.5, 2};
    printf("%d %g\n", sum(x, 3), sum(y, 2));
}
#include <vector>
#include <algorithm>
template <class K, class V> V lookup(const K *keys, const V *vals, int n, K k) {
    struct Item { K key; V val; };
    std::vector<Item> items;
    for (int i = 0; i < n; i++)
        items.push_back(Item{keys[i], vals[i]});
    for (auto &it : items)
        if (it.key == k)
            return it.val;
    return V();
}
struct Run {
    Run() {
        int k[] = {1, 2};
        char v[] = {'a', 'b'};
        printf("%c\n", lookup(k, v, 2, 2));
    }
} run;
