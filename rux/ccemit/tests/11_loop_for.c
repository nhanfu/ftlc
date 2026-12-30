int main(void) {
  int s = 0;
  for (int i = 0; i < 12; i++) {
    if (i == 7) continue;
    s += i * i;
  }
  int t = 1;
  for (int i = 2; i <= 6; i++) t *= i;
  return (s + t) & 255;
}
