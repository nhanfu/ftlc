struct S { int x; int f(int y) { return x + y; } };
namespace N { int g(int a) { return a * 2; } }
template<class T> T id(T v) { return v; }
int main() { S s{3}; return N::g(s.f(4)) + id<int>(1); }
