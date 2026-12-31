int f(int n) {
  int s = 0;
  int i = 0;
  while (i < n) {
    int c = (i > 3) - (i < 3);
    if (c == 0) s = s + 1;
    if (c > 0) s = s + 2;
    i = i + 1;
  }
  return s;
}
int main(void) { return f(10); }
