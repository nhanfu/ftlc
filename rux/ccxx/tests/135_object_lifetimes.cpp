// A member template that makes a class template of a closure, and temporaries of aggregates with destructors that a
// result, an initializer or a by-value parameter takes over.
#include <cstdio>

struct Job {
    virtual long run() = 0;
    virtual ~Job() {}
};
template <class F> struct Holder : Job {
    F f;
    long pad[4];
    Holder(F g) : f(g) {
        for (int i = 0; i < 4; i++)
            pad[i] = i;
    }
    long run() { return f() + pad[3]; }
};
struct Task {
    Job *job;
    long size;
    template <class F> Task(F f) {
        job = new Holder<F>(f);
        size = sizeof(Holder<F>);
    }
    template <class F> long run(F f) {
        Holder<F> *h = new Holder<F>(f);
        long r = h->run() * 100 + sizeof(Holder<F>);
        delete h;
        return r;
    }
};

struct P {
    int v;
    ~P() { printf("~P%d ", v); }
};
static P braced(int v) { return P{v}; }
static P listed(int v) { return {v}; }
static P either(int v) {
    if (v > 0)
        return P{v};
    return P{-v};
}
static P guarded(int v) {
    P guard{100 + v};
    return P{v};
}
static void take(P p) { printf("take %d | ", p.v); }

int main() {
    long a = 1, b = 2, c = 3;
    Task t([=]() { return a + b + c; });
    printf("%ld %ld %ld\n", t.job->run(), t.size, t.run([=]() { return a + b; }));
    delete t.job;
    { P x = braced(1); printf("| %d | ", x.v); } printf("\n");
    { P x = listed(2); printf("| %d | ", x.v); } printf("\n");
    { P x = either(3); P y = either(-4); printf("| %d %d | ", x.v, y.v); } printf("\n");
    { P x = guarded(5); printf("| %d | ", x.v); } printf("\n");
    { P x = P{8}; printf("| %d | ", x.v); } printf("\n");
    { braced(9); printf("| "); } printf("\n");
    { take(P{10}); printf("| "); } printf("\n");
    { take(braced(11)); printf("| "); } printf("\n");
    return 0;
}
