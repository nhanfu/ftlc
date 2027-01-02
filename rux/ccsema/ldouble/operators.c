#include <ldouble.h>
long double a, b;
unsigned u;
unsigned long w;
char c;
double d;
float f;
int r;
void arithmetic(void) {
  a = a + b; a = a - 1; a = 2 * a; a = a / 2.5;
  a += b; a -= d; a *= f; a /= w;
  a = -a; a = +b; a = -2.5L;
  a++; ++b; a--; --b;
}
void compare(void) {
  r = a < b; r = a <= b; r = a > b; r = a >= b; r = a == b; r = a != b;
  r = !a; r = a && b; r = a || 0; r = a ? 1 : 2;
  if (a) r = 1;
  while (a) a--;
}
void convert(void) {
  a = u; a = w; a = c; a = d; a = f; a = r;
  c = a; u = a; w = a; d = a; f = a; r = a; r = (int)(a * 2);
  d = 1.5L; f = 0.1L;
}
int main(void) {
  arithmetic();
  compare();
  convert();
  return r;
}
