#include <cstdio>
#include <stdexcept>
struct NotFound : std::runtime_error {
    int key;
    NotFound(int k) : std::runtime_error("not found"), key(k) {}
};
namespace nn {
struct A {
    int v;
    A(int v) : v(v) {}
};
}
class Big {
public:
    virtual int f() { return t[200]; }
    char t[256];
    Big() {
        for (int i = 0; i < 256; i++)
            t[i] = i % 100;
    }
};
class Bigger : public Big {
public:
    int f() override { return t[201]; }
};
int get(int k) {
    if (k < 0)
        throw std::invalid_argument("negative key");
    if (k > 5)
        throw NotFound(k);
    return k * 2;
}
int main() {
    int keys[] = {1, -1, 9};
    for (int k : keys) {
        try {
            printf("%d;", get(k));
        } catch (const NotFound &e) {
            printf("%s %d;", e.what(), e.key);
        } catch (const std::exception &e) {
            printf("%s;", e.what());
        }
    }
    try {
        throw std::out_of_range("range");
    } catch (std::logic_error &e) {
        printf("logic %s\n", e.what());
    }
    nn::A a = nn::A(3);
    try {
        throw nn::A(5);
    } catch (const nn::A &e) {
        printf("%d %d %d\n", a.v, nn::A(4).v, e.v);
    }
    Bigger b1;
    Bigger b2 = b1;
    Bigger b3;
    b3.t[201] = 5;
    b3 = b2;
    Big *p = &b2;
    printf("%d %d %d\n", p->f(), b3.f(), b2.t[255]);
    return 0;
}
