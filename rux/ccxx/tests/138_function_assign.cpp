// assigning to a std::function after it was made
#include <cstdio>
#include <functional>
static int doubled(int x) { return x * 2; }
static void hello() { puts("hello"); }
struct P {
    std::function<void()> done;
    std::function<int(int)> map;
};
int main() {
    P p;
    p.done = [] { puts("lambda"); };
    p.done();
    p.done = hello;
    p.done();
    int k = 10;
    p.map = [k](int x) { return x + k; };
    printf("%d\n", p.map(1));
    p.map = doubled;
    printf("%d\n", p.map(4));
    std::function<int(int)> other = p.map;
    p.map = nullptr;
    printf("%d %d\n", !p.map, other(5));
    p.map = other;
    printf("%d\n", p.map(6));
    std::function<int(int)> none = nullptr;
    printf("%d\n", !none);
}
