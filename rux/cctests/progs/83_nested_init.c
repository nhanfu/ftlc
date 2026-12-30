#include <stdio.h>
struct inner { int a[3]; char name[8]; };
struct outer { struct inner in[2]; double w; const char *tag; };
static struct outer g = {
  .in = { { .a = {1, 2}, .name = "ab" }, { .a = {[2] = 7}, .name = {'x', 'y'} } },
  .w = 0.5,
  .tag = "t",
};
int main(void) {
  struct outer loc = g;
  loc.in[0].a[0] = 99;
  printf("%d %d %d %s\n", g.in[0].a[0], g.in[1].a[2], loc.in[0].a[0], g.in[1].name);
  printf("%.1f %s %d\n", loc.w, loc.tag, (int)sizeof g);
  return 0;
}
