// `auto` functions, templates and methods that return a class, and nested template calls
#include <cstdio>
#include <string>

struct V {
    int x;
    int y;
};

auto mk(int a) {
    V out;
    out.x = a;
    out.y = a + 1;
    return out;
}

template <class T> auto mkt(T a) { return V{a, a * 2}; }

struct M {
    int k;
    auto get() const {
        V out{k, k};
        return out;
    }
};

auto text(int a) {
    std::string s(a, 'x');
    return s;
}

template <class It> struct View {
    It b;
    It e;
    It begin() const { return b; }
    It end() const { return e; }
};
template <class It> View<It> of(It a, It b) {
    View<It> out{a, b};
    return out;
}
template <class R> int first(R &&r) { return *r.begin(); }

int main() {
    V a = mk(3);
    auto b = mkt(4);
    M m{5};
    auto c = m.get();
    printf("%d%d %d%d %d%d %s\n", a.x, a.y, b.x, b.y, c.x, c.y, text(3).c_str());
    int z[3] = {7, 8, 9};
    printf("%d\n", first(of(z, z + 3)));
}
