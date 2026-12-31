int g, h;
extern void ext(void);
int f(int c) {
  int t;
  ext();
  t = g;
  if (c) h = t;
  else h = 2;
  return h;
}
int main(void) { return f(1); }
