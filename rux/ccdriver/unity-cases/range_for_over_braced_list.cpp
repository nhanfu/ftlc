#include <cstdio>
#include <initializer_list>
struct P {
    int a, b;
};
int main() {
    int x = 1, y = 2;
    for (auto p : {P{x, y}, P{y, x}}) printf("%d%d\n", p.a, p.b);
}
