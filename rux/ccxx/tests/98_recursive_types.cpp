// Classes that hold themselves in containers and smart pointers, and smart pointers to a base.
#include <cstdio>
#include <map>
#include <memory>
#include <vector>

struct Tree {
    int v;
    std::vector<Tree> kids;
};
struct Trie {
    std::map<char, Trie *> kids;
    bool end = false;
};
struct Link {
    int v;
    std::unique_ptr<Link> next;
};
struct Node {
    std::vector<Node *> edges;
    int id = 0;
};

struct Shape {
    virtual int sides() const { return 1; }
    virtual ~Shape() { printf("~S"); }
};
struct Square : Shape {
    int sides() const override { return 4; }
    ~Square() override { printf("~Q"); }
};

template <class T> struct Box {
    T v;
    Box() : v(T()) {}
    T zero() {
        T x{};
        return x;
    }
};

static int sum(const Tree &t) {
    int s = t.v;
    for (const auto &k : t.kids)
        s += sum(k);
    return s;
}

int main() {
    Tree t{1, {}};
    t.kids.push_back(Tree{2, {}});
    t.kids.push_back({3, {}});
    t.kids[0].kids.push_back({4, {}});
    Tree copy = t;
    printf("%d %d\n", sum(t), sum(copy));

    Trie root;
    const char *words[] = {"to", "tea", "ten"};
    for (const char *w : words) {
        Trie *c = &root;
        for (const char *p = w; *p; p++) {
            auto &n = c->kids[*p];
            if (!n)
                n = new Trie();
            c = n;
        }
        c->end = true;
    }
    printf("%d %d\n", (int)root.kids.size(), (int)root.kids['t']->kids.size());

    auto head = std::make_unique<Link>();
    head->v = 1;
    head->next = std::make_unique<Link>();
    head->next->v = 2;
    for (Link *p = head.get(); p; p = p->next.get())
        printf("%d", p->v);
    Node a, b;
    b.id = 7;
    a.edges.push_back(&b);
    printf(" %d\n", a.edges[0]->id);

    Box<int *> bp;
    Box<double> bd;
    printf("%d%d%g\n", (int)(bp.v == nullptr), (int)(bp.zero() == nullptr), bd.zero());

    std::map<int, int> counts;
    counts['a'] = 1;
    counts['a']++;
    printf("%d %d\n", (int)counts.size(), counts[97]);

    {
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(std::make_unique<Square>());
        shapes.push_back(std::make_unique<Shape>());
        std::unique_ptr<Shape> one = std::make_unique<Square>();
        printf("%d%d%d ", shapes[0]->sides(), shapes[1]->sides(), one->sides());
        one = std::make_unique<Square>();
        printf("\n");
    }
    printf("\n");
    {
        std::shared_ptr<Shape> p = std::make_shared<Square>();
        printf("%d %ld ", p->sides(), p.use_count());
        std::vector<std::shared_ptr<Shape>> v;
        v.push_back(std::make_shared<Square>());
        v.push_back(p);
        printf("%d %ld ", v[0]->sides(), p.use_count());
        std::shared_ptr<Shape> q = std::make_unique<Square>();
        printf("%d\n", q->sides());
    }
    printf("\n");
}
