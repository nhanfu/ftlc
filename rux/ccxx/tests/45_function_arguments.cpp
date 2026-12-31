#include <stdio.h>
template <class T, class Less> void sort(T *a, int n, Less less) {
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (less(a[j], a[i])) { T t = a[i]; a[i] = a[j]; a[j] = t; }
}
template <class F> int apply(F f, int x) { return f(x); }
template <class T, class F> void each(const T *a, int n, F f) {
    for (int i = 0; i < n; i++) f(a[i]);
}
int twice(int x) { return 2 * x; }
bool by_len(const char *a, const char *b) {
    int i = 0;
    while (a[i] && b[i]) i++;
    return !a[i] && b[i];
}
int main() {
    int a[] = {3, 1, 2};
    sort(a, 3, [](int x, int y) { return x > y; });
    const char *w[] = {"ccc", "a", "bb"};
    sort(w, 3, by_len);
    each(a, 3, [](int v) { printf("%d", v); });
    each(w, 3, [](const char *s) { printf(" %s", s); });
    printf(" %d %d\n", apply(twice, 4), apply([](int x) { return x + 1; }, 4));
    return 0;
}
