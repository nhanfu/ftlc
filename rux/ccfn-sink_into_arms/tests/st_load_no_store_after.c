int g, h;
int f(int c) {
  int t = g;
  if (c) h = t;
  else h = 2;
  return h;
}
int main(void) { return f(1); }
