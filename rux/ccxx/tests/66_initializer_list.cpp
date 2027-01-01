#include <cstdio>
#include <initializer_list>
#include <string>
struct Bag {
    int d[16];
    int n;
    Bag() : d{}, n(0) {}
    Bag(std::initializer_list<int> l) : n(0) {
        for (int v : l)
            d[n++] = v;
    }
    Bag(int a) : n(1) { d[0] = a * 100; }
    void show() const {
        for (int i = 0; i < n; i++)
            printf("%d,", d[i]);
        printf(" ");
    }
};
struct Words {
    std::string s;
    Words(std::initializer_list<std::string> l) {
        for (const std::string &w : l)
            s += w;
    }
};
struct D {
    int k;
    D(std::initializer_list<double> l) : k(l.size()) {
        for (double v : l)
            printf("%g ", v);
    }
};
static int sum(std::initializer_list<int> l) {
    int s = 0;
    for (const int *p = l.begin(); p != l.end(); ++p)
        s += *p;
    return s;
}
static void take(const Bag &b) { b.show(); }
int main() {
    Bag a{1, 2, 3};
    Bag b = {4, 5};
    Bag c(6);
    Bag e{7};
    Bag f{};
    Bag *g = new Bag{8, 9};
    a.show(); b.show(); c.show(); e.show(); f.show(); g->show();
    take({10, 11});
    take(Bag{12});
    int x = 3;
    printf("%d %d ", sum({x, x + 1, sum({1, 1})}), (int)std::initializer_list<int>{1, 2}.size());
    for (int i = 0; i < 2; i++) {
        Bag h{i, i + 1};
        h.show();
    }
    Words w{"ab", "cd", "e"};
    D d{1, 2.5, 3};
    printf("%s %d\n", w.s.c_str(), d.k);
    static Bag st{2, 2};
    st.show();
    printf("\n");
    return 0;
}
