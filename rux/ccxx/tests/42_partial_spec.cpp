#include <stdio.h>
template <class T> struct Traits { static const int n = 1; };
template <class T> struct Traits<T *> { static const int n = 2; };
template <class T> struct Traits<const T *> { static const int n = 3; };
template <class A, class B> struct Same { static const bool v = false; };
template <class A> struct Same<A, A> { static const bool v = true; };
template <class T> struct Box {
    T x;
    int size() { return 1; }
};
template <class T> struct Box<T *> {
    T *x;
    int size() { return 2; }
};
int main() {
    int y;
    Box<int *> b{&y};
    Box<int> c{3};
    printf("%d %d %d %d%d %d%d\n", Traits<int>::n, Traits<int *>::n, Traits<const char *>::n, Same<int, long>::v,
           Same<int, int>::v, b.size(), c.size());
    return 0;
}
