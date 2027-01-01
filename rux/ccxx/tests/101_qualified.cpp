#include <cstdio>
#include <stdexcept>
#include <string>
class Err : public std::runtime_error {
public:
    int code;
    Err(const std::string &m, int c) : std::runtime_error(m), code(c) {}
};
namespace n {
enum class E { A, B };
}
class Outer {
    static inline int count = 0;

public:
    class Inner {
    public:
        int v = 3;
        void hit() { count++; }
    };
    enum class Col : unsigned char { R, G = 5, B };
    static int c() { return count; }
    Col col = Col::G;
};
struct S {
    enum Kind { X, Y };
    static Kind k() { return Y; }
};

int main() {
    try {
        throw Err("boom", 7);
    } catch (const Err &e) {
        printf("%s %d\n", e.what(), e.code);
    }
    try {
        throw std::invalid_argument(std::string("bad") + "!");
    } catch (const std::exception &e) {
        printf("%s\n", e.what());
    }
    n::E x = n::E::B;
    Outer::Inner i;
    i.hit();
    i.hit();
    Outer::Col c = Outer::Col::B;
    Outer o;
    if (int k = i.v; k > 2) printf("%d %d %d %d %d\n", Outer::c(), (int)c, k, (int)x, (int)o.col);
    switch (c) {
        using enum Outer::Col;
        case R: puts("R"); break;
        case B: puts("B"); break;
        default: break;
    }
    switch (S::k()) {
        case S::X: puts("X"); break;
        case S::Kind::Y: puts("Y"); break;
    }
}
