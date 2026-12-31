#include <stdio.h>
template <class T> class Stack {
    T *d;
    int n, cap;
public:
    explicit Stack(int c = 4) : d(new T[c]), n(0), cap(c) {}
    ~Stack() { delete[] d; }
    Stack(const Stack &) = delete;
    void push(const T &v) { if (n == cap) grow(); d[n++] = v; }
    T pop() { return d[--n]; }
    bool empty() const { return n == 0; }
private:
    void grow() {
        T *e = new T[cap * 2];
        for (int i = 0; i < n; i++) e[i] = d[i];
        delete[] d;
        d = e;
        cap *= 2;
    }
};
struct Point { int x, y; Point(int a = 0, int b = 0) : x(a), y(b) {} Point operator+(const Point &o) const { return Point(x + o.x, y + o.y); } };
template <class T> T sum(T *a, int n) { T s = T(); for (int i = 0; i < n; i++) s = s + a[i]; return s; }
int main() {
    Stack<int> s;
    for (int i = 0; i < 10; i++) s.push(i);
    int t = 0;
    while (!s.empty()) t = t * 2 + s.pop();
    printf("%d\n", t);
    Stack<Point> ps(1);
    ps.push(Point(1, 2));
    ps.push({3, 4});
    Point q = ps.pop() + ps.pop();
    printf("%d %d\n", q.x, q.y);
    int a[3] = {1, 2, 3};
    double b[2] = {0.5, 0.25};
    Point c[2] = {Point(1, 1), Point(2, 2)};
    Point sc = sum(c, 2);
    printf("%d %.2f %d,%d\n", sum(a, 3), sum(b, 2), sc.x, sc.y);
    return 0;
}
