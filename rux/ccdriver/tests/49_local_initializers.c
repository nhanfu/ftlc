int printf(const char *fmt, ...);
struct Pt { int x; int y; };
struct Box { struct Pt p; int a[3]; char label[5]; };
int main(void) {
  struct Box b = { { 3, 4 }, { 5, 6 }, "hi" };
  int nums[6] = { [4] = 40, [1] = 10 };
  double ds[4] = { 1.5, [3] = 4.5 };
  char text[8] = "abc";
  int *q = nums + 1;
  struct Pt pts[2] = { { 7, 8 }, { .y = 9, .x = 6 } };
  printf("%d %d %d %d %d %s\n", b.p.x, b.p.y, b.a[0], b.a[1], b.a[2], b.label);
  printf("%d %d %d %.1f %.1f %s\n", nums[1], nums[4], *q, ds[0], ds[3], text);
  printf("%d %d %d %d\n", pts[0].x, pts[0].y, pts[1].x, pts[1].y);
  return (b.p.x + nums[1] + nums[4] + (int)ds[3] + pts[1].y) & 127;
}
