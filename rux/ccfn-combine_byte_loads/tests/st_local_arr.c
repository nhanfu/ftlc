unsigned f(unsigned x, unsigned y) {
  unsigned char a[4];
  a[0] = (unsigned char)x;
  a[1] = (unsigned char)y;
  return a[0] | ((unsigned)a[1] << 8);
}
int main(void) { return (int)f(1, 2); }
