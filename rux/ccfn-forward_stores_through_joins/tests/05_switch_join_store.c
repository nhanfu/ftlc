short sh;
int f(int k, unsigned char *b) {
  switch (k) {
  case 0: b[0] = 10; break;
  case 1: b[0] = 20; break;
  default: b[0] = 30; break;
  }
  return b[0] + sh;
}
int main(void) { unsigned char a[4] = {0}; return f(1, a); }
