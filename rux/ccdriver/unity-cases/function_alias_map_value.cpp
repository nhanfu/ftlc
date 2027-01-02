#include <cstdio>
#include <functional>
#include <unordered_map>
template <typename K, typename V> using Map = std::unordered_map<K, V>;
template <typename S> using Function = std::function<S>;
struct P {
    Map<int, Function<void()>> late;
};
int main() {
    P p;
    printf("%zu\n", p.late.size());
}
