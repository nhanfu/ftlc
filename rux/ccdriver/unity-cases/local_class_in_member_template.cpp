#include <cstdio>
struct M {
    int depth = 0;
    template <class T> int f(T v) {
        struct Busy {
            M& m;
            explicit Busy(M& m) : m(m) { m.depth++; }
            ~Busy() { m.depth--; }
        } busy{*this};
        return v + depth;
    }
};
int main() {
    M m;
    int r = m.f(1);
    printf("%d %d\n", r, m.depth);
}
