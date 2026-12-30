int printf(const char *fmt, ...);
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
void add_to(double *x, double v) { *x = *x + v; }
struct S { int a; double b; };
void bump(struct S *s, int n) { s->a += n; s->b += (double)n * 0.5; }
int main(void) {
  int x = 5, y = 9;
  swap(&x, &y);
  double d = 1.25;
  add_to(&d, 2.5);
  struct S s = { 3, 0.5 };
  bump(&s, 4);
  int arr[3] = { 10, 20, 30 };
  swap(arr, arr + 2);
  printf("%d %d %.2f %d %.2f %d %d %d\n", x, y, d, s.a, s.b, arr[0], arr[1], arr[2]);
  return x + y + (int)d + s.a + (int)s.b + arr[0];
}
