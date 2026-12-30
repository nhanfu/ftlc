int printf(const char *fmt, ...);
double gsum = 0.0;
double f10f(float a, float b, float c, float d, float e, float f, float g, float h, float i, float j) {
  return (double)a + (double)b + (double)c + (double)d + (double)e + (double)f + (double)g + (double)h + (double)i + (double)j;
}
double mix14(int a, double b, int c, double d, int e, double f, int g, double h, int i, double j, int k, double l, int m, double n) {
  return (double)a + b + (double)c + d + (double)e + f + (double)g + h + (double)i + j + (double)k + l + (double)m + n;
}
struct F { float x; double y; };
struct F gf = { 1.5f, 2.25 };
int main(void) {
  double a = f10f(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  double b = mix14(1, 0.5, 2, 1.5, 3, 2.5, 4, 3.5, 5, 4.5, 6, 5.5, 7, 6.5);
  gsum = a + b + (double)gf.x + gf.y;
  printf("%.1f %.1f %.2f %.2f\n", a, b, (double)gf.x, gf.y);
  printf("%.2f\n", gsum);
  return ((int)a + (int)b + (int)gf.y) & 127;
}
