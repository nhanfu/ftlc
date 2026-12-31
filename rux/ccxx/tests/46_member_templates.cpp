#include <stdio.h>
struct S {
    int base = 1;
    template <class T> T twice(T v) { return v + v + base - 1; }
    int both() { return twice(2) + (int)twice(2.5); }
};
namespace n {
class List {
    int d[8];
    int count = 0;
public:
    void add(int v) { d[count++] = v; }
    template <class F> void each(F f) const {
        for (int i = 0; i < count; i++) f(d[i]);
    }
    template <class Pred> int count_if(Pred p) {
        int c = 0;
        for (int i = 0; i < count; i++)
            if (p(d[i])) c++;
        return c;
    }
};
}
bool odd(int v) { return v % 2 == 1; }
int main() {
    S s;
    printf("%d %.1f %d\n", s.twice(3), s.twice(1.5), s.both());
    n::List l;
    for (int i = 1; i <= 5; i++) l.add(i * 3);
    l.each([](int v) { printf("%d;", v); });
    printf(" %d %d\n", l.count_if(odd), l.count_if([](int v) { return v > 6; }));
    return 0;
}
