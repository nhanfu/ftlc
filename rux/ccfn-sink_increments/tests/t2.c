int a[16];
int g(int x) {
  a[0] = x++;
  a[1] = x * 3;
  a[2] = x;
  a[3] = x--;
  a[4] = x + 7;
  a[5] = x;
  return a[0] + a[3];
}
int main(void) { return g(11); }
