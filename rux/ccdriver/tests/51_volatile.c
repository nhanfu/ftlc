int printf(const char *fmt, ...);
volatile int gv = 5;
int main(void) {
  volatile int x = 3;
  volatile unsigned int u = 10u;
  x = x + 2;
  gv = gv + 1;
  u = u * 3u;
  printf("%d %d %u\n", x, gv, u);
  volatile int arr[3];
  arr[0] = x + gv;
  arr[1] = arr[0] * 2;
  arr[2] = arr[1] - 1;
  printf("%d %d %d\n", arr[0], arr[1], arr[2]);
  return (x + gv + (int)u + arr[2]) & 127;
}
