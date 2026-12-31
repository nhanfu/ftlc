int g, h, k;
int f(int c) {
  int t = g;
  if (c) { h = t; k = t + 1; }
  else h = 0;
  return h + k;
}
int main(void) { return f(1); }
