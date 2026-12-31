unsigned long all_ones(void) {
  unsigned char b[8];
  b[0] = 0xff; b[1] = 0xff; b[2] = 0xff; b[3] = 0xff;
  b[4] = 0xff; b[5] = 0xff; b[6] = 0xff; b[7] = 0xff;
  return *(unsigned long *)b;
}
int ones_pair(void) {
  int a[2];
  a[0] = -1; a[1] = -1;
  return a[0] + a[1];
}
int main(void) { return (int)all_ones() + ones_pair(); }
