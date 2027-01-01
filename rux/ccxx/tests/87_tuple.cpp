#include <cstdio>
#include <string>
#include <tuple>
std::tuple<int, std::string, double> get() { return {1, "a", 2.5}; }
int main() {
    auto [i, s, d] = get();
    printf("%d %s %g\n", i, s.c_str(), d);
    int x, y;
    std::tie(x, y) = std::make_tuple(3, 4);
    auto t = std::make_tuple(x, y, 'c');
    printf("%d %d %d %c\n", x, y, std::get<0>(t) + std::get<1>(t), std::get<2>(t));
}
static void more() {
    std::tuple<int, int> a{1, 2}, b{1, 3};
    printf("%d %d\n", a < b, a == b);
    std::pair<int, std::string> p{4, "four"};
    printf("%d %s\n", std::get<0>(p), std::get<1>(p).c_str());
    std::get<1>(a) = 10;
    auto [u, v] = a;
    printf("%d %d\n", u, v);
    int m = 1, n = 2;
    std::tie(m, n) = std::make_tuple(n, m);
    printf("%d %d\n", m, n);
    std::string s;
    int k;
    std::tie(k, s) = p;
    printf("%d %s\n", k, s.c_str());
}
struct Runner {
    ~Runner() { more(); }
} runner;
