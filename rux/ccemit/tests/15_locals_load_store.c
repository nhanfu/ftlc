int main(void) {
  int a[8];
  long l[4];
  unsigned char b[4];
  for (int i = 0; i < 8; i++) a[i] = i * 3 + 1;
  for (int i = 0; i < 4; i++) l[i] = (long)a[i] * -1000000L;
  for (int i = 0; i < 4; i++) b[i] = (unsigned char)(a[i] + l[i] / 1000000L);
  int s = 0;
  for (int i = 0; i < 8; i++) s += a[i];
  for (int i = 0; i < 4; i++) s += (int)(l[i] / 1000000L) + b[i];
  return s & 255;
}
