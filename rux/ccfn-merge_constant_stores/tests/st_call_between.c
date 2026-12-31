extern void touch(unsigned char *p);
int cb(void) {
  unsigned char b[4];
  b[0] = 1; b[1] = 2; touch(b); b[2] = 3; b[3] = 4;
  return b[0] + b[3];
}
int main(void) { return cb(); }
