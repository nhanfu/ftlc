struct P { int x; int y; };
int main(void) {
  int a = ((struct P){3, 4}).y;
  struct P *p = &(struct P){5, 6};
  return a + p->x;
}
