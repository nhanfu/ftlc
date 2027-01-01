#include <cstdio>
#include <string>
#include <vector>
struct S {
    char d[4];
    S() { d[0] = 0; }
    S(const char *s) {
        d[0] = s[0];
        d[1] = 0;
    }
    ~S() { printf("~%s ", d); }
};
struct Q {
    S n;
    int a;
};
struct P {
    std::string name;
    int age;
};
namespace n {
struct T {
    int v;
    T(int v) : v(v) {}
};
}
using namespace n;
class A {
public:
    virtual ~A() = default;
    virtual T make() const { return 5; }
};
class B : public A {
public:
    T make() const override { return T(6); }
};
struct O {
    O &operator<<(const T &s) {
        printf("%d", s.v);
        return *this;
    }
    O &operator<<(int v) {
        printf("%d", v);
        return *this;
    }
};
struct C {
    int n = 3;
    int size() { return n; }
    T pop() {
        n--;
        return T(n);
    }
};
int main() {
    Q p = {"x", 3};
    printf("%s%d ", p.n.d, p.a);
    Q q{};
    Q r{"z"};
    printf("%s%d ", r.n.d, r.a);
    std::vector<P> v = {{"An", 30}, {"Binh", 2}};
    P arr[] = {{"Chi", 3}};
    P x{"Dung", 4};
    v.push_back(x);
    v.push_back({"E", 5});
    for (auto &it : v)
        printf("%s%d ", it.name.c_str(), it.age);
    printf("%s %s ", arr[0].name.c_str(), x.name.c_str());
    printf("%s ", (true ? x.name : "none").c_str());
    printf("%s\n", (v.empty() ? x.name : "none").c_str());
    B b;
    A *a = &b;
    printf("%d ", a->make().v);
    O o;
    C c;
    o << c.size() << c.pop() << c.pop() << c.size();
    std::vector<double> d;
    d.push_back(1);
    printf(" %g\n", d[0]);
    return 0;
}
