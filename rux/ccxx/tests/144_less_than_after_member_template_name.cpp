#include <cstdio>
struct Buf {
    template <class T> T elem(T v) { return v; }
};
struct Ty {
    int elem;
    int kind;
};
int main() {
    Ty t{-1, 2};
    if (t.elem < 0 && t.kind == 2) {
        printf("%d\n", t.elem);
    }
}
