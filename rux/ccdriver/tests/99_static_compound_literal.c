struct P { int x; int y; };
struct P *gp = &(struct P){5, 6};
int *ip = &(int){42};
int f(void) {
  static int *p = &(int){7};
  static struct P s = {1, 2};
  return *p + s.x + s.y;
}
int main(void) { return gp->x * 10 + gp->y + *ip + f(); }
