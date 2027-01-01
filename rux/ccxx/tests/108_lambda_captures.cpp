// lambdas that capture class objects by value or return them
#include <algorithm>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>

using std::string;

struct D {
    std::string n;
    ~D() { printf("~%s ", n.c_str()); }
};

template <class F> void run(F f) { f(); }

std::function<int()> plus_one(int a) {
    return [a]() { return a + 1; };
}

std::function<std::string()> shout(std::string a) {
    return [a]() { return a + "!"; };
}

int main() {
    std::string s = "hi";
    auto f = [s]() { printf("%s\n", s.c_str()); };
    s += "x";
    f();
    std::vector<int> v{1, 2, 3};
    auto g = [=](int i) { return v[i]; };
    v[0] = 9;
    printf("%d\n", g(0));
    auto p = std::make_shared<int>(5);
    {
        auto h = [p]() { return *p; };
        int got = h();
        printf("%d %ld\n", got, p.use_count());
    }
    printf("%ld\n", p.use_count());
    {
        D d{"d"};
        {
            auto a = [d]() { printf("%s ", d.n.c_str()); };
            a();
            auto b = a;
            b();
        }
        std::vector<std::string> w{"b", "a"};
        std::string k = "a";
        auto n = std::count_if(w.begin(), w.end(), [k](const std::string &x) { return x == k; });
        printf("%ld ", (long)n);
    }
    printf("\n");
    run([s]() { printf("%s", s.c_str()); });
    [s]() { printf("%d\n", (int)s.size()); }();
    auto z = []() { return std::string("zz"); };
    auto r = [](int n) {
        string out;
        for (int i = 0; i < n; i++) out += "ab";
        return out;
    };
    std::string got = r(3);
    printf("%s %s %s\n", z().c_str(), r(2).c_str(), got.c_str());
    auto q = [s]() { return s + "!"; };
    auto rep = [&](int i) { return std::string(i, 'z'); };
    printf("%s %s %s\n", q().c_str(), rep(3).c_str(), s.c_str());
    auto one = plus_one(1);
    auto yo = shout("yo");
    printf("%d %s\n", one(), yo().c_str());
}
