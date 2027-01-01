#include <stdio.h>
struct N {
    int v;
    int w = 7;
};
N mk() { return {4}; }
void pr(N n) { printf("%d%d,", n.v, n.w); }
template <class T> struct Node {
    T v;
    Node *next = nullptr;
};
template <class T> class List {
    Node<T> *head = nullptr;

public:
    void push(const T &v) {
        auto *x = new Node<T>{v, head};
        head = x;
    }
    struct It {
        Node<T> *p;
        T &operator*() { return p->v; }
        It &operator++() {
            p = p->next;
            return *this;
        }
        bool operator!=(const It &o) const { return p != o.p; }
    };
    It begin() { return {head}; }
    It end() { return {nullptr}; }
    ~List() {
        while (head) {
            auto *t = head;
            head = head->next;
            delete t;
        }
    }
};
int main() {
    N a = mk();
    pr(a);
    pr({5, 6});
    pr(N{8});
    N b{a};
    pr(b);
    N c = {};
    pr(c);
    N d{};
    pr(d);
    N e{1};
    N f = {2, 3};
    pr(e);
    pr(f);
    N *p = new N{};
    pr(*p);
    N *q = new N{9, 9};
    pr(*q);
    printf("\n");
    List<int> l;
    l.push(1);
    l.push(2);
    for (int v : l)
        printf("%d", v);
    printf("\n");
    return 0;
}
