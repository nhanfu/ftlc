double mix16(int a, double b, int c, double d, int e, double f, int g, double h,
             int i, double j, int k, double l, int m, double n, int o, double p) {
  return (double)a + b * 2 + (double)c * 3 + d * 4 + (double)e * 5 + f * 6
    + (double)g * 7 + h * 8 + (double)i * 9 + j * 10 + (double)k * 11 + l * 12
    + (double)m * 13 + n * 14 + (double)o * 15 + p * 16;
}
double mix16b(int a, int b, int c, int d, int e, int f, int g, double a2, double b2,
              double c2, double d2, double e2, double f2, double g2, double h2, double i2) {
  return a + b + c + d + e + f + g + a2 + b2 + c2 + d2 + e2 + f2 + g2 + h2 + i2;
}
int main(void) {
  double r = mix16(1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6, 6.5, 7, 7.5, 8, 8.5);
  double s = mix16b(1,2,3,4,5,6,7, 10.5, 11.5, 12.5, 13.5, 14.5, 15.5, 16.5, 17.5, 18.5);
  return (int)(r + s) & 127;
}
