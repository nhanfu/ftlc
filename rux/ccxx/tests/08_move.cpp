extern "C" int printf(const char *fmt, ...);

struct Buf {
    int *d;
    int n;
    Buf(int n) : d(new int[n]), n(n) { d[0] = n * 10; }
    ~Buf() { delete[] d; printf("drop%d ", n); }
    Buf(Buf &&o) : d(o.d), n(o.n) { o.d = nullptr; o.n = 0; printf("move "); }
    Buf &operator=(Buf &&o) {
        if (this != &o) { delete[] d; d = o.d; n = o.n; o.d = nullptr; o.n = 0; }
        return *this;
    }
};

struct Val {
    int v;
    Val(int x) : v(x) {}
    Val(const Val &o) : v(o.v) { printf("copy "); }
    ~Val() { printf("~%d ", v); }
};

void take(Val b) { printf("took %d ", b.v); b.v = 1; }
void eat(Buf b) { printf("eat %d ", b.n); }
int which(int &x) { return 1; }
int which(int &&x) { return 2; }
int twice(const int &x) { return x * 2; }

struct P { int a, b; };
struct G {
    int x;
    G(int v) : x(v) {}
    ~G() { printf("~G%d ", x); }
};
P make(const G &g) { P p; p.a = g.x; p.b = 2; return p; }
P outer() { G g(3); return make(g); }

struct Own {
    int *p;
    Own() : p(new int(4)) {}
    ~Own() { delete p; }
};

int main() {
    {
        Buf a(3);
        Buf c(static_cast<Buf &&>(a));
        Buf e(1);
        e = static_cast<Buf &&>(c);
        printf("%d %d %d %d\n", a.n, c.n, e.n, e.d[0]);
        eat(static_cast<Buf &&>(e));
        printf("%d\n", e.n);
    }
    printf("\n");
    Val a(5);
    take(a);
    take(Val(8));
    printf("%d\n", a.v);
    int n = 0;
    printf("%d %d %d\n", which(n), which(3), which(static_cast<int &&>(n)));
    int &&r = static_cast<int &&>(n);
    r = 6;
    printf("%d %d %d\n", n, twice(n), twice(21));
    P p = outer();
    printf("%d %d\n", p.a, p.b);
    Own o;
    printf("%d\n", *o.p);
    return 0;
}
