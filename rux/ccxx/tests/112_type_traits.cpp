// type traits in `if constexpr`, and templates instantiated for several number types
#include <cstdio>
#include <string>
#include <type_traits>

template <class T> void kind(const T &x) {
    if constexpr (std::is_same_v<T, std::string>)
        printf("str:%s ", x.c_str());
    else if constexpr (std::is_integral_v<T>)
        printf("int:%d ", (int)x);
    else if constexpr (std::is_floating_point_v<T>)
        printf("float:%.1f ", (double)x);
    else if constexpr (std::is_pointer_v<T>)
        printf("ptr ");
    else
        printf("other ");
}

struct S {};

template <class A, class B> void cmp() {
    if constexpr (std::is_same_v<A, B> && std::is_arithmetic_v<A>)
        printf("same ");
    else
        printf("diff ");
}

int main() {
    kind(std::string("a"));
    kind(3);
    kind('c');
    kind(2.5);
    kind((unsigned long long)7);
    kind(true);
    int v = 0;
    kind(&v);
    kind(S{});
    cmp<int, int>();
    cmp<int, long>();
    cmp<S, S>();
    cmp<double, double>();
    printf("\n");
}
