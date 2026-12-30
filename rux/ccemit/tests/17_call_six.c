int f6(int a, int b, int c, int d, int e, int g) {
  int den = g;
  if (den == 0) den = 1;
  return (a - b) * (c + d) - (e / den) + (e % den) + g;
}
int main(void) {
  return f6(100, 3, 7, 5, 23, 4) & 255;
}
