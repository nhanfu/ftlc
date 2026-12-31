#include <stdio.h>

struct B {
    virtual ~B() {}
    virtual int f() { return 1; }
};
struct D : B {
    int f() override { return 2; }
    int g() { return 5; }
};
struct E : D {};
struct F : B {};

struct M {
    int v;
    M() : v(3) { printf("M "); }
};
struct S {
    M m;
    int k;
};

int t(B *p) {
    D *d = dynamic_cast<D *>(p);
    if (d) return d->g();
    return 0;
}

union U {
    int i;
    unsigned char b[4];
};

void jumps() {
    int i = 0;
again:
    if (++i < 3) goto again;
    for (;;) {
        if (i > 5) goto done;
        ++i;
    }
done:
    printf("%d\n", i);
}

int main() {
    D d;
    E e;
    F f;
    B b;
    printf("%d %d %d %d %d\n", t(&d), t(&e), t(&f), t(&b), t(nullptr));
    B *p = new D, *q = new D(), *r = new B[2];
    printf("%d %d %d\n", p->f(), q->f(), r[1].f());
    delete p;
    delete q;
    delete[] r;
    S *s = new S;
    S local;
    S many[2];
    S *z = new S();
    printf("%d %d %d %d\n", s->m.v, local.m.v, many[1].m.v, z->k);
    U u;
    u.i = 0x01020304;
    printf("%d %d\n", u.b[0], u.b[3]);
    jumps();
    return 0;
}
