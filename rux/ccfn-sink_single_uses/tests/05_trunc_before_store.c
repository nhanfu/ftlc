long g;
int f(long a) {
  int x = (int)(a + 1);
  long y = a >> 1;
  g = (long)x;
  return (int)y;
}
int main(void) { return f(17); }
