#include <cstddef>
#include <cstdio>
#include <memory>
struct S {
    int v = 0;
    void f(int *) { v += 1; }
    void f(std::nullptr_t) { v += 10; }
    S &operator=(std::nullptr_t) { v += 100; return *this; }
};
int main() {
    S s;
    int x = 0;
    s.f(&x);
    s.f(nullptr);
    s = nullptr;
    std::nullptr_t n = nullptr;
    printf("%d %d\n", s.v, n == nullptr);
}
