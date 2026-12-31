extern "C" int printf(const char *fmt, ...);

namespace geo {
    struct Pt { int x, y; };
    typedef int coord;
    int sum(Pt p) { return p.x + p.y; }
    namespace deep { struct Id { coord v; }; }
}

struct Outer {
    struct Node { int v; Node *next; };
    Node head;
    int total() const {
        int s = 0;
        for (const Node *n = &head; n; n = n->next) s += n->v;
        return s;
    }
};

struct Vec {
    int x, y;
    Vec operator+(const Vec &o) const { return {x + o.x, y + o.y}; }
    bool operator<(const Vec &o) const { return x < o.x; }
    friend int dot(const Vec &a, const Vec &b) { return a.x * b.x + a.y * b.y; }
};

struct Flag {
    int v;
    explicit Flag(int n) : v(n) {}
    explicit operator bool() const { return v != 0; }
};

struct Pair { Vec a, b; };

Vec origin() { return {}; }
Vec unit() { return Vec{1, 1}; }

int main() {
    geo::Pt p{3, 4};
    geo::coord c = 5;
    geo::deep::Id id{c};
    printf("%d %d %d\n", geo::sum(p), sum(p), id.v);

    Outer::Node tail{5, nullptr};
    Outer o;
    o.head.v = 2;
    o.head.next = &tail;
    printf("%d\n", o.total());

    Vec a{1, 2}, b = Vec{3, 4};
    Vec s = a + b;
    Vec z = origin(), u = unit();
    printf("%d %d %d %d\n", s.x, s.y, a < b, dot(a, b));
    printf("%d %d %d %d\n", z.x, z.y, u.x, u.y);
    Pair pr{{1, 2}, {3}};
    printf("%d %d %d %d\n", pr.a.x, pr.a.y, pr.b.x, pr.b.y);

    Flag on(1), off(0);
    if (on) printf("on ");
    if (!off) printf("not-off ");
    printf("%d %d\n", on && !off ? 1 : 0, off || off ? 1 : 0);
    int n = 0;
    Flag left(3);
    while (left) { ++n; --left.v; }
    printf("%d\n", n);
    return n;
}
