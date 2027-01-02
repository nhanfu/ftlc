#include <cstdio>
#include <unordered_set>
template <typename T, typename... H> using Set = std::unordered_set<T, H...>;
int main() {
    Set<int> s;
    s.insert(3);
    printf("%zu\n", s.size());
}
