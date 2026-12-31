int sum(int n) {
  const signed char t[6] = {-1, -128, 127, 0, -5, 9};
  int s = 0;
  for (int i = 0; i < n; i++) s += t[i % 6];
  return s;
}
int main(void) { return sum(20); }
