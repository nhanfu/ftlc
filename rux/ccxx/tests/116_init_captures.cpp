// lambda captures with an initializer, and explicit template arguments that end in `>>`
#include <cstdio>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Noisy {
    int id;
    Noisy(int i) : id(i) { printf("make%d ", id); }
    Noisy(const Noisy &o) : id(o.id) { printf("copy%d ", id); }
    Noisy(Noisy &&o) : id(o.id) { o.id = 0; printf("move%d ", id); }
    ~Noisy() { printf("drop%d ", id); }
};

int main() {
    auto f = [n = 0]() mutable { return ++n; };
    f();
    int y = 4;
    auto g = [z = y * 2, &r = y] {
        r++;
        return z;
    };
    int a = g();
    printf("%d %d %d\n", f(), a, y);
    {
        std::vector<int> v{1, 2, 3};
        std::string s = "hi";
        auto h = [w = std::move(v), t = s + "!", p = std::make_unique<int>(5)] { return (int)w.size() + (int)t.size() + *p; };
        int got = h();
        printf("%d %d\n", got, (int)v.size());
    }
    {
        Noisy x(7);
        auto k = [m = std::move(x)] { return m.id; };
        printf("| %d %d\n", k(), x.id);
    }
    printf("\n");
    auto p = std::make_unique<std::vector<int>>(3, 9);
    auto q = std::make_shared<std::vector<std::vector<int>>>(2, std::vector<int>(3, 1));
    printf("%d %d %d\n", (int)p->size(), (int)q->size(), (*q)[1][2]);
}
