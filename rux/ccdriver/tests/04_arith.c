int main(void) {
  int a = 17;
  int b = 5;
  long x = (long)a * 1000003L;
  unsigned int u = 4000000000u;
  int r = a + b * 3;
  r += (a - b) * 2;
  r += a % b + a / b;
  r += (int)(x / 7L % 1000L);
  r += (int)(u / 7u % 97u);
  return r & 255;
}
