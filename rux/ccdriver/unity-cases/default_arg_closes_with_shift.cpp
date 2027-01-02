#include <cstdio>
template <class T> struct Box {
    T v;
};
template <class T, class H = Box<T>> struct Holder {
    H h;
};
int main() {
    Holder<int> x{{7}};
    printf("%d\n", x.h.v);
}
