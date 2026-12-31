int f(int n) {
  int s = 0;
  int i;
  for (i = 0; i < n; i++) s += i * 3;
  return s;
}
int main(void) { return f(10); }
