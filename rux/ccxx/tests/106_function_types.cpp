#include <cstdio>
#include <functional>
#include <set>
#include <string>
#include <utility>
#include <vector>
struct T {
    int v;
    T(int v) : v(v) {}
};
struct F {
    std::string operator()(int n) const { return std::string(n, 'z'); }
};
struct B {
    virtual int f(int &x) = 0;
    virtual int g(const int &x) { return 0; }
    virtual std::string name(const std::string &a, std::string b) { return a + b; }
    virtual const int &id() const = 0;
    virtual ~B() {}
};
struct D : B {
    int k = 4;
    int f(int &x) override {
        x++;
        return x;
    }
    int g(const int &x) override { return x; }
    std::string name(const std::string &a, std::string b) override { return b + a; }
    const int &id() const override { return k; }
};
static int take(std::string &&a) {
    std::string r = a + "!";
    return r.size();
}
template <class R> R copy_of(const R &v) {
    R r = v;
    return r;
}
int main() {
    std::function<int(T)> a = [](T t) { return t.v; };
    T t(3);
    printf("%d %d %d\n", a(t), a(T(4)), a(5));
    std::function<int(const std::string &)> len = [](const std::string &s) { return (int)s.size(); };
    std::string s = "abc";
    printf("%d %d\n", len(s), len("hello"));
    std::function<std::string(std::string, int)> rep = [](std::string a, int n) -> std::string {
        std::string r;
        for (int i = 0; i < n; i++) r += a;
        return r;
    };
    std::function<std::string()> q = []() -> std::string { return "q"; };
    std::function<std::string(int)> z = F{};
    int seen = 0;
    std::function<void(int &)> inc = [&](int &x) {
        x++;
        seen++;
    };
    int k = 1;
    inc(k);
    printf("%s %s %s %d %d\n", rep("ab", 3).c_str(), q().c_str(), z(3).c_str(), k, seen);
    D d;
    B *p = &d;
    int n = 4;
    int r = p->f(n);
    printf("%d %d %d %s %d\n", r, n, p->g(7), p->name(s, "y").c_str(), p->id());
    printf("%d %s\n", take("x"), copy_of(std::string("copied")).c_str());
    auto cmp = [](const std::pair<int, int> &x, const std::pair<int, int> &y) { return x.second < y.second; };
    std::set<std::pair<int, int>, decltype(cmp)> st(cmp);
    st.insert({1, 9});
    st.insert({2, 3});
    for (auto &e : st) printf("%d ", e.first);
    printf("\n");
}
