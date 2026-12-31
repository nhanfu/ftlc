#include <stdio.h>
#include <string.h>
struct Shape {
  virtual double area() const = 0;
  virtual const char *name() const { return "shape"; }
  virtual ~Shape() {}
  bool operator<(const Shape &o) const { return area() < o.area(); }
};
struct Circle : public Shape {
  double r;
  explicit Circle(double r) : r(r) {}
  double area() const override { return 3 * r * r; }
  const char *name() const override { return "circle"; }
};
struct Rect : Shape {
  double w, h;
  Rect(double w, double h) : w{w}, h{h} {}
  double area() const override { return w * h; }
  const char *name() const override { return "rect"; }
  ~Rect() override { printf("~rect "); }
};
class Counter {
  static int total;
  static const int LIMIT = 100;
  int n_ = 0;
public:
  Counter &inc() { ++n_; ++total; return *this; }
  int get() const { return n_; }
  static int all() { return total; }
};
int Counter::total = 0;
class Str {
  char *p; size_t n;
public:
  Str(const char *s = "") : n(strlen(s)) { p = new char[n + 1]; memcpy(p, s, n + 1); }
  Str(const Str &o) : Str(o.p) {}
  Str &operator=(const Str &o) { if (this != &o) { delete[] p; n = o.n; p = new char[n + 1]; memcpy(p, o.p, n + 1); } return *this; }
  ~Str() { delete[] p; }
  Str operator+(const Str &o) const { char *t = new char[n + o.n + 1]; strcpy(t, p); strcat(t, o.p); Str r(t); delete[] t; return r; }
  char &operator[](size_t i) { return p[i]; }
  const char *c_str() const { return p; }
  size_t size() const { return n; }
  bool operator==(const Str &o) const { return strcmp(p, o.p) == 0; }
};
int main() {
  Shape *s[3] = {new Circle(1), new Rect(2, 5), new Circle(2)};
  for (int i = 0; i < 2; i++) for (int j = 0; j < 2 - i; j++) if (*s[j + 1] < *s[j]) { Shape *t = s[j]; s[j] = s[j + 1]; s[j + 1] = t; }
  for (Shape *p : s) printf("%s=%.1f ", p->name(), p->area());
  for (int i = 0; i < 3; i++) delete s[i];
  printf("\n");
  Counter a, b; a.inc().inc().inc(); b.inc(); printf("%d %d %d\n", a.get(), b.get(), Counter::all());
  Str x = "hello", y(" world"); Str z = x + y; z[0] = 'J'; Str w; w = z; w = w;
  printf("%s %zu %d %d\n", w.c_str(), w.size(), w == z, x == y);
  return 0;
}
