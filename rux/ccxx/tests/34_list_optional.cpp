#include <stdio.h>
#include <string.h>
struct Node { int v; Node *next; };
struct List {
    Node *head = nullptr;
    int size = 0;
    void push(int v) { head = new Node{v, head}; ++size; }
    int sum() const { int s = 0; for (Node *p = head; p; p = p->next) s += p->v; return s; }
    void reverse() { Node *prev = nullptr; while (head) { Node *n = head->next; head->next = prev; prev = head; head = n; } head = prev; }
    ~List() { while (head) { Node *n = head->next; delete head; head = n; } }
};
template <class T> struct Opt {
    bool has; T val;
    Opt() : has(false), val() {}
    Opt(T v) : has(true), val(v) {}
    explicit operator bool() const { return has; }
    T get_or(T d) const { return has ? val : d; }
};
Opt<int> parse(const char *s) {
    int n = 0;
    if (!*s) return Opt<int>();
    for (; *s; ++s) { if (*s < '0' || *s > '9') return {}; n = n * 10 + (*s - '0'); }
    return Opt<int>(n);
}
int main() {
    List l;
    for (int i = 1; i <= 5; i++) l.push(i * i);
    l.reverse();
    printf("%d %d %d\n", l.size, l.sum(), l.head->v);
    Opt<int> a = parse("123"), b = parse("x1"), c = parse("");
    printf("%d %d %d %d\n", a.get_or(-1), b.get_or(-1), c.get_or(-1), a ? 1 : 0);
    if (auto d = parse("7")) printf("%d\n", d.val);
    int grid[3][4] = {};
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 4; ++j) grid[i][j] = i * j;
    printf("%d %zu %zu\n", grid[2][3], sizeof(grid) / sizeof(grid[0]), sizeof(grid[0]) / sizeof(int));
    char word[] = "stressed";
    for (size_t i = 0, j = strlen(word) - 1; i < j; i++, j--) { char t = word[i]; word[i] = word[j]; word[j] = t; }
    printf("%s\n", word);
    return 0;
}
