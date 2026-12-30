int sum9(int a, int b, int c, int d, int e, int f, int g, int h, long i) {
  return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + (int)i * 9;
}
double mix12(int a, double b, int c, double d, int e, double f, int g, double h, int i, double j, int k, double l) {
  return a + b + c + d + e + f + g + h + i + j + k + l;
}
double manyf(double a, double b, double c, double d, double e, double f, double g, double h, double i, double j, double k) {
  return a + b + c + d + e + f + g + h + i + j + k;
}
int main(void) {
  int s = sum9(1, 2, 3, 4, 5, 6, 7, 8, 9);
  int m = (int)mix12(1, 2.0, 3, 4.0, 5, 6.0, 7, 8.0, 9, 10.0, 11, 12.0);
  int f = (int)manyf(1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0);
  return s + m + f;
}
