#include <array>
#include <cstdio>
#include <string>
struct P { int x, y; };
struct C { std::array<int, 3> v{}; std::string names[2] = {"a", "b"}; };
int main() {
    std::array<std::string, 2> a = {"x", "yz"};
    for (auto &s : a)
        printf("%s ", s.c_str());
    std::array<P, 2> p = {{{1, 2}, {3, 4}}};
    std::array<std::string, 3> b = {"q"};
    C c;
    c.v[1] = 5;
    printf("%d [%s%s%s] %d%d %s%s\n", p[1].y, b[0].c_str(), b[1].c_str(), b[2].c_str(), c.v[0], c.v[1],
           c.names[0].c_str(), c.names[1].c_str());
}
