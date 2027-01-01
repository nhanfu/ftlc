// range-for bodies that are a whole `if`/`for` statement, and mutable references after instances of swap
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

struct E {
    int v, w;
};

static void bump(int &x) { x++; }
static void show(const int &x) { printf("%d ", x); }

int main() {
    E a[3] = {{1, 2}, {3, 4}, {5, 6}};
    int s = 0;
    for (const auto &[v, w] : a)
        if (v > 1) {
            s += w;
        } else {
            s -= 1;
        }
    printf("%d\n", s);
    for (auto [v, w] : a)
        for (int i = 0; i < v; i++) {
            s += i;
        }
    printf("%d\n", s);
    for (int x : {1, 2, 3})
        if (x & 1) {
            s += x;
        }
    printf("%d\n", s);

    std::vector<int> n{3, 1, 2};
    std::reverse(n.begin(), n.end());
    std::string t = "abc";
    std::next_permutation(t.begin(), t.end());
    int k = 1;
    bump(k);
    char c = 'x';
    show(c);
    show(k);
    printf("%s %d%d%d\n", t.c_str(), n[0], n[1], n[2]);
}
