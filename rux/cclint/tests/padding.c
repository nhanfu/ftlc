#include <stdio.h>
struct S { char a; int b; char c; };
typedef struct { char a; double d; char b; } T;
struct U { char a; int b; char c; } __attribute__((packed));
struct V {
  char a;
  long b;
  short c;
  int d;
  char e;
};
struct W { int a; char b; };
union Q { struct { char a; int b; char c; } in; long x; };
struct X { char a[3]; int b; char c[5]; long d; char e; };
struct F { int a : 3; long b; char c; };
struct G { char a; struct S s; char z; };
int main(void) {
  struct Y { char a; int *p; char b; } y = {0};
  return y.a;
}
