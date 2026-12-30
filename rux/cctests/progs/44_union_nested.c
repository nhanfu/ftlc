#include <stdio.h>
struct rec {
  int kind;
  union {
    struct { int x, y; } pt;
    struct { long len; char tag; } blob;
    double w;
  } u;
};
static void show(const struct rec *r) {
  switch (r->kind) {
    case 0: printf("pt %d %d\n", r->u.pt.x, r->u.pt.y); break;
    case 1: printf("blob %ld %c\n", r->u.blob.len, r->u.blob.tag); break;
    default: printf("w %.2f\n", r->u.w); break;
  }
}
int main(void) {
  struct rec rs[3];
  int i;
  rs[0].kind = 0; rs[0].u.pt.x = 3; rs[0].u.pt.y = -7;
  rs[1].kind = 1; rs[1].u.blob.len = 1234567L; rs[1].u.blob.tag = 'Z';
  rs[2].kind = 2; rs[2].u.w = 2.625;
  for (i = 0; i < 3; i++) show(&rs[i]);
  return 0;
}
