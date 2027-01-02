static int hits[4];
int f(int i, int x) {
  int h = hits[i & 3];
  if (x > 0) { hits[i & 3] = x; x = x + h; }
  else x = h - 1;
  return x;
}
int main(void) { return f(1, 5) * 100 + f(1, 7); }
