int br(int c) {
  unsigned char b[4];
  b[0] = 1; b[1] = 2;
  if (c) { b[2] = 3; b[3] = 4; } else { b[2] = 5; }
  return b[0] + b[2];
}
int main(void) { return br(1); }
