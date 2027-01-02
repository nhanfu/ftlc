#include <cstddef>
#include <cstdio>
struct S {
    int v;
    S() : v(0) {}
    S &operator=(std::nullptr_t) {
        v = 2;
        return *this;
    }
};
int main() {
    S s;
    s = nullptr;
    printf("%d\n", s.v);
}
