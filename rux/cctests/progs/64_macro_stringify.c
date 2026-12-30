#include <stdio.h>
#define STR(x) #x
#define XSTR(x) STR(x)
#define CAT(a, b) a##b
#define VAR(n) CAT(var, n)
int VAR(1) = 11;
int VAR(2) = 22;
int main(void) {
  printf("%s\n", STR(hello world));
  printf("%s\n", XSTR(__LINE__));
  printf("%d %d\n", VAR(1), var2);
  printf("%s\n", STR("q\"x"));
  return 0;
}
