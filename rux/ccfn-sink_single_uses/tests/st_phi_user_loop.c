int g;
int f(int n) {
  int i = 0;
  int s = 0;
  while (i < n) {
    int t = i * 5;
    s = s + t;
    i = i + 1;
  }
  g = s;
  return s;
}
int main(void) { return f(6); }
