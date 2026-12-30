#include <cassert>
void f(int x) {
  assert(x == 'a' && s == '\n');
  assert(s == "a  b (" && t == "\\");
  assert(	x	+	1	);
  assert(x == 1 || x == 2);
}
void g(int y) {
  assert(y%2==0 && "a\"b" );
  assert(y == "\\" && "x\"");
}
