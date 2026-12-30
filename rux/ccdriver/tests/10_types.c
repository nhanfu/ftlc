int main(void) {
  unsigned char a = 250;
  signed char b = -100;
  unsigned short s = 65000;
  short t = -300;
  int r = 0;
  r += a + b;
  r += s / 7;
  r += t % 11;
  r += (a < b) + (b < 0) + (s > 60000) + (t < -200);
  return (int)((long)r & 255);
}
