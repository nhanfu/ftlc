struct P { int x; int y; };
struct B { struct P p[2]; int v[3]; };
struct B gb = { .p[1].y = 7, .p[0] = {8, 9}, .v = {[1] = 4} };
static int use_global(void) { return gb.p[0].x + gb.p[0].y * 10 + gb.p[1].y * 100 + gb.v[1] * 1000; }
static int use_local(void) {
  struct B lb = { .p[1].y = 7, .p[0] = {8, 9}, .v = {[1] = 4} };
  struct P a[3] = { [2].x = 5, [0].y = 3, [1] = {.y = 2, .x = 1} };
  return lb.p[0].x + lb.p[0].y * 10 + lb.p[1].y * 100 + lb.v[1] * 1000 + a[0].y + a[1].x * 3 + a[1].y * 5 + a[2].x * 7;
}
int main(void) { return (use_global() + use_local()) & 255; }
