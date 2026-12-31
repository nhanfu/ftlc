#include <iostream>
#include <map>
#include <string>
#include <vector>
struct B { int k; virtual ~B() {} };
struct D : B { unsigned a : 3, b : 7; double d[4]; union { int i; float f; }; std::string s; };
int counter = 3; D gd;
static int helper(const D& x, int* p) { int q = x.a + *p; for (int i = 0; i < 3; ++i) q += i; return q; }
template <class T> T twice(T v) { return v + v; }
int main(int argc, char** argv) {
    std::map<std::string, std::vector<int>> m; m["x"].push_back(argc);
#line 77 "other.src"
    D d; d.a = 1; alignas(64) char buf[100]; buf[0] = 1;
    std::cout << helper(d, &argc) << m.size() << twice(2.5) << buf[0] << d.s << "\n";
}
