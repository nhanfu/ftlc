// global and local char arrays initialized by string literals, and raw string literals
#include <stdio.h>
static const char r[] = {"ab"};
char s[5] = {"xy"};
const char t[] = R"(raw
"line" \n)";
const char *d = R"xx(a )" b)xx" "tail";
char u[8] = "hi";
unsigned char w[] = "uc";
namespace N { constexpr char k[] = "ns"; }
struct P { char n[4]; int v; };
P p = {"pq", 3};
int main() {
  char l[] = {"lo"};
  char l2[6] = "abc";
  printf("%s %zu %s %zu\n", r, sizeof(r), s, sizeof(s));
  printf("%s|%zu %s %s %zu %s %zu\n", t, sizeof(t), d, u, sizeof(u), (char *)w, sizeof(w));
  printf("%s %s %d %s %zu %s %d\n", N::k, p.n, p.v, l, sizeof(l), l2, (int)l2[4]);
  s[3] = 'z';
  u[5] = 'q';
  printf("%c %c %d\n", s[3], u[5], (int)s[4]);
  return 0;
}
