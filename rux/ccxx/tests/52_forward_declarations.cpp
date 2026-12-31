#include <stdio.h>
class Node;
struct Stats;
class List {
public:
    Node *head = nullptr;
    void push(int v);
    int sum(Stats *out);
};
struct Stats {
    int count;
};
class Node {
public:
    int v;
    Node *next;
    Node(int v, Node *n) : v(v), next(n) {}
};
void List::push(int v) { head = new Node(v, head); }
int List::sum(Stats *out) {
    int s = 0;
    out->count = 0;
    for (Node *n = head; n; n = n->next) {
        s += n->v;
        out->count++;
    }
    return s;
}
int main() {
    List l;
    Stats st;
    l.push(2);
    l.push(3);
    int s = l.sum(&st);
    printf("%d %d\n", s, st.count);
    return 0;
}
