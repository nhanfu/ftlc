#include <stdio.h>
void show(auto x) { printf("%d;", (int)x); }
auto add(auto a, const auto &b) { return a + b; }
struct P {
    void put(auto v) const { printf("p%d;", (int)v); }
};
enum class C { R, G };
int main() {
    show(1);
    show(2.5);
    printf("%d %.1f;", add(1, 2), add(1.5, 2.0));
    P p;
    p.put(3.5);
    printf("\n");
    C c = C::G;
    switch (int v = 3; c) {
    case C::R:
        printf("r");
        break;
    case C::G:
        printf("g%d", v);
        break;
    }
    switch (int k = 2) {
    case 2:
        printf("two%d", k);
    }
    printf("\n");
    return 0;
}
