// concepts and requires-clauses constrain templates; the programs here do not depend on which are taken out
#include <concepts>
#include <cstdio>
#include <string>
#include <type_traits>

template <class T>
concept Num = std::is_arithmetic_v<T>;

template <class T>
concept Addable = requires(T a, T b) {
    a + b;
};

template <Num T> T add(T a, T b) { return a + b; }
auto sq(Num auto x) { return x * x; }
template <class T>
    requires Num<T> && (sizeof(T) > 1)
T neg(T x) {
    return -x;
}
template <Addable T> T twice(const T &x) { return x + x; }
template <std::integral T> T half(T x) { return x / 2; }
template <class T> void show(T x)
    requires std::is_integral_v<T>
{
    printf("[%d]", (int)x);
}
template <class T, class U>
    requires(!std::is_same_v<T, U> || Num<T>)
void pair_of(T a, U b) {
    printf("{%d %d}", (int)a, (int)b);
}

int main() {
    printf("%d %d %d ", add(1, 2), sq(3), neg(4));
    printf("%s %d ", twice(std::string("ab")).c_str(), half(9));
    show(5);
    pair_of(1, 2.5);
    printf("\n");
}
