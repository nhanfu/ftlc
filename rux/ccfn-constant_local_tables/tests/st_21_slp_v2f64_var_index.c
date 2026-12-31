double f(int i) {
  const double t[4] = {1.0, 2.0, 3.0, 4.0};
  int k = i & 2;
  return t[k] + t[k + 1];
}
int main(void) { return (int)f(2); }
