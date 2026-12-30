int main(void) {
  unsigned char a = 250;
  unsigned char b = 10;
  signed char c = -100;
  unsigned short s = 65000;
  short t = -300;
  int sum = 0;
  sum += a + b;
  sum += c * 2;
  sum += s / 7;
  sum += t % 11;
  sum += (a < b) + (c < 0) + (s > 60000) + (t < -200);
  return (int)((long)sum & 255);
}
