struct A {
  char a;
  long b;
  char c;
};
struct B {
  char a;
  long b;
  char c;
};
struct C {
  char a;
  long b;
  char c;
};
struct D {
  char a;

  long b;
  char c;
};
struct E {
  char a, b;
  long c;
  char d;
};
typedef struct {
  char a; /* one */
  long b;
  char *c;
  char d;
} F;
struct G {
  char a;
  long b;
  char c;
};
struct H {
  struct H *next;
  int v;
};
struct I {
  char a;
  long b[2];
  int (*f)(int);
  char c;
};
int main(void) {
  struct A a = {1, 2, 3};
  struct B b = {.a = 1};
  struct C c = {0};
  struct G g;
  g.a = 0;
  struct G gs[2] = {{1, 2, 3}};
  return a.a + b.a + c.a + g.a + gs[0].a;
}
