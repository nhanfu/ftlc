// the type traits that name a type, and the value traits outside `if constexpr`
#include <cstdio>
#include <type_traits>

template <class T> using plain = std::decay_t<T>;

template <class T> auto twice(T &&x) {
    using U = std::decay_t<T>;
    static_assert(std::is_arithmetic<U>::value, "num");
    U y = x;
    return y + y;
}

template <class T> std::enable_if_t<std::is_integral_v<T>, int> only(T x) { return (int)x + 1; }

template <class T> typename std::enable_if<true, T>::type same(T x) { return x; }

template <class T> struct Holder {
    typedef std::remove_reference_t<T> value;
    typedef std::conditional_t<(sizeof(T) > 4), long, int> wide;
    value v;
};

template <class P> int deref(P p) {
    std::remove_pointer_t<P> copy = *p;
    return copy + 1;
}

int main() {
    printf("%d %.1f %d %d\n", twice(3), twice(1.5), only(4), (int)std::is_same<int, int>::value);
    plain<const int &> a = 5;
    std::add_pointer_t<int> pa = &a;
    std::remove_const_t<const long> b = 7;
    b += 1;
    printf("%d %ld %d %d\n", *pa, b, same(9), deref(pa));
    Holder<int &> h;
    h.v = 3;
    printf("%d %d\n", h.v, (int)sizeof(Holder<double>::wide));
    printf("%d%d%d%d%d\n", std::is_const_v<const int>, std::is_const_v<int>, std::is_unsigned_v<unsigned>,
           std::is_signed_v<int>, std::is_reference_v<int &>);
}
