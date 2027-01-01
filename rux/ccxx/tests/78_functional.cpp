#include <cstdio>
#include <functional>
#include <vector>
#include <string>
static int twice(int x) { return x * 2; }
static int apply(const std::function<int(int, int)> &f, int a, int b) { return f(a, b); }
struct Button {
    std::function<void()> on_click;
    void click() { if (on_click) on_click(); else printf("none\n"); }
};
int main() {
    std::function<int(int)> f = twice;
    printf("%d\n", f(4));
    int k = 10;
    std::function<int(int, int)> add = [k](int x, int y) { return x + y + k; };
    printf("%d %d\n", apply(add, 1, 2), apply([](int x, int y) { return x * y; }, 3, 4));
    f = [&k](int x) { return x + k; };
    k = 20;
    printf("%d\n", f(1));
    std::vector<std::function<int(int)>> ops;
    ops.push_back(twice);
    ops.push_back([](int x) { return -x; });
    for (auto &op : ops)
        printf("%d ", op(5));
    printf("\n");
    Button b;
    b.click();
    int count = 0;
    b.on_click = [&count]() { count++; };
    b.click();
    b.click();
    printf("%d %d\n", count, b.on_click != nullptr);
}
