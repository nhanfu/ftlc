int printf(const char *fmt, ...);
float half(float x) { return x * 0.5f; }
struct P { int a; double b; };
struct P gp = { 3, 1.25 };
int main(void) {
  int n = 6;
  double d = 2.5;
  printf("%.1f %.1f %.2f %.2f\n", 4.0, (double)n, half(5), gp.b);
  printf("%d %ld %u %x %c %s %.3f %g\n", -7, 5000000000L, 4000000000u, 255, 65, "ok", d * 2.0, 0.25);
  printf("%5d|%-5d|%05d|%.2f|%10.2f|\n", 42, 42, 42, 3.14159, -1.5);
  printf("%d %d %d\n", 0, 1, 2);
  return n + (int)(d * 2.0) + gp.a;
}
