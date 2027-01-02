#include <cstdio>
#include <memory>
#include <vector>
struct S {
    std::unique_ptr<std::vector<int>> v;
};
int main() {
    S s;
    if (!s.v) s.v = std::make_unique<decltype(s.v)::element_type>();
    s.v->push_back(3);
    printf("%zu\n", s.v->size());
}
