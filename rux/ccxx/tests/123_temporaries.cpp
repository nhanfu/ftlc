// temporaries on the way out of a function, `auto &&` lambdas, moving pairs, string::compare
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

struct T {
    std::string s;
    T(const char *c) : s(c) { printf("c "); }
    T(T &&o) : s(o.s) { printf("mv "); }
    T(const T &o) : s(o.s) { printf("cp "); }
    ~T() { printf("d "); }
    int n() const { return s.size(); }
};

int f(int d) {
    if (d == 1)
        return T("abc").n();
    for (int i = 0; i < d; i++)
        if (i == 2)
            return T("xyz1").n();
    if (d == 0)
        printf("%d ", T("q").n());
    else
        printf("z ");
    while (d < 0)
        d += T("mm").n();
    return -d;
}

void deep(int d) {
    if (d == 0)
        throw std::out_of_range("bad " + std::to_string(d));
    deep(d - 1);
}

int main() {
    for (int d = -3; d < 5; d++)
        printf("= %d\n", f(d));
    try {
        deep(3);
    } catch (const std::logic_error &e) {
        printf("caught %s\n", e.what());
    }
    std::variant<int, std::string, double> x = 3;
    int seen = 0;
    for (int i = 0; i < 3; i++) {
        std::visit([&](auto &&a) { seen += sizeof(a) > 0; }, x);
        if (i == 0)
            x = std::string("str");
        else
            x = 2.5;
    }
    auto add = [](auto &&a, auto b) {
        a += b;
        b += 100;
        return a + b;
    };
    int one = 1, two = 2;
    int r1 = add(one, two);
    int r2 = add(5, two);
    printf("%d %d %d %d %d\n", seen, r1, one, r2, two);
    std::string s = "hello";
    printf("%d %d %d %d\n", s.compare("hellp") < 0, s.compare("hel"), s.compare("hello world"), s.compare(s));
    T t("pp");
    std::pair<T, int> p{std::move(t), 2};
    printf("| %s %d\n", p.first.s.c_str(), p.second);
}
