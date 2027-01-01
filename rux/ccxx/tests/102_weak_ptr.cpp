#include <cstdio>
#include <memory>
#include <utility>
#include <vector>
struct N {
    int v;
    N(int v) : v(v) {}
    ~N() { printf("dtor %d\n", v); }
};
struct Node {
    int id;
    std::weak_ptr<Node> parent;
    std::vector<std::shared_ptr<Node>> kids;
    Node(int id) : id(id) {}
    ~Node() { printf("node %d gone\n", id); }
};
int main() {
    std::weak_ptr<N> w;
    {
        auto s = std::make_shared<N>(5);
        w = s;
        if (auto l = w.lock()) printf("%d %ld %ld\n", l->v, s.use_count(), w.use_count());
        std::weak_ptr<N> w2 = w;
        printf("%d\n", w2.expired());
    }
    printf("%d %ld\n", w.expired(), w.use_count());
    if (!w.lock()) printf("empty\n");
    {
        auto root = std::make_shared<Node>(1);
        auto kid = std::make_shared<Node>(2);
        kid->parent = root;
        root->kids.push_back(kid);
        if (auto p = kid->parent.lock()) printf("parent %d kids %zu\n", p->id, p->kids.size());
    }
    std::unique_ptr<int[]> a(new int[4]{1, 2, 3, 4});
    a[2] = 9;
    int sum = 0;
    for (int i = 0; i < 4; i++) sum += a[i];
    std::unique_ptr<int[]> b = std::move(a);
    printf("%d %d %d\n", sum, a ? 1 : 0, b[3]);
}
