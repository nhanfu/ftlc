// Forms of FTLC's own headers: anonymous union and struct members, `constexpr` constructors, `consteval`
// functions and variable templates.
#include <cstdio>

struct Arg {
    union {
        long i;
        unsigned long u;
        const char *p;
    };
    struct {
        int lo, hi;
    };
    int kind = 7;
    constexpr Arg(long v) : i(v), lo(1), hi() {}
    template <class T> constexpr Arg(const T *s) : p(s), lo(2), hi(3) { kind = 1; }
    union Tag {
        int a;
        unsigned b;
    } tag;
};

template <class T> consteval int width() { return sizeof(T); }
template <class T> constexpr bool small = sizeof(T) < 8;
template <class... A> inline constexpr bool none_eight = ((width<A>() != 8) && ...);

int main() {
    Arg a(-3L), b("xy");
    Arg c = a;
    a.tag.a = -1;
    printf("%ld %lu %d %d %d\n", a.i, b.p[1] + 0ul, a.lo, a.hi, a.kind);
    printf("%s %d %d %d %ld %u\n", b.p, b.lo, b.hi, b.kind, c.i, a.tag.b);
    printf("%d %d %d %d\n", small<int>, small<long>, none_eight<int, char>, none_eight<int, long>);
    printf("%d\n", width<short>());
    return 0;
}
