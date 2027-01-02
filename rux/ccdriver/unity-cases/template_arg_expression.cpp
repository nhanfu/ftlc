#include <array>
#include <cstdio>
constexpr int total = 23, used = 8;
int main() {
    std::array<int, total - used> x{};
    printf("%zu\n", x.size());
}
