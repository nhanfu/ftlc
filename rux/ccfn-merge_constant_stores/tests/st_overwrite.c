unsigned int ow(void) {
  unsigned char b[4];
  b[0] = 1; b[0] = 2; b[1] = 3; b[2] = 0; b[3] = 0;
  return *(unsigned int *)b;
}
int main(void) { return (int)ow(); }
