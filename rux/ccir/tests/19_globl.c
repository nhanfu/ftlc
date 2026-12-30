int a = 1;
static int b = 2;
const int c[4] = {3, 4, 5, 6};
int d[5];
static long e;
int main(void) {
  int s = a + b + c[0] + c[3] + (int)e;
  for (int i = 0; i < 5; i++) d[i] = i + a;
  return s + d[4];
}
