#include <stdio.h>
template <class T> int f(T) { return 1; }
template <> int f<int>(int) { return 2; }
template <class T> const char *nm(T *) { return "other"; }
template <> const char *nm<char>(char *) { return "char"; }
int main() {
    char c = 'a';
    long l = 3;
    printf("%d%d%d %s %s\n", f(1.0), f(1), f<int>(4), nm(&c), nm(&l));
    return 0;
}
