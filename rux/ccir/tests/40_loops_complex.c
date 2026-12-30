int f(int n) {
  int s = 0, i = 0;
  while (i < n) {
    int j = 0;
    while (j < i) {
      if ((i + j) & 1) s += i * j;
      else s -= i + j;
      j++;
    }
    if (s > 1000) s %= 1000;
    i++;
  }
  return s;
}
int main(void) { return f(20); }
