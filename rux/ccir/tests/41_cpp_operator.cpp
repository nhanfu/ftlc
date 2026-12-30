template<class A, class B> A pick(A a, B b) { return a; }
struct S { int x; operator int() const { return x + 3; } int f(int y) const { return x * y; } };
namespace N { int g(int v) { return v - 1; } }
int main() {
  S s{4};
  return pick<int,long>(s.f(2), 2L) + (int)s + N::g(5);
}
