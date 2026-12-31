int g, h, k;
int f(int c, int d) {
  int t = g * 6;
  if (c) {
    if (d) h = t + 1;
    else k = 2;
  } else {
    h = 3;
  }
  return h + k;
}
int main(void) { return f(1, 1); }
