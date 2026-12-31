unsigned long buf[16];
void f(unsigned n) {
  unsigned i;
  for (i = 0; i < n; i++)
    buf[i] = (unsigned long)(i * 3) | 0x2200000000ull;
}
int main(void) { f(6); return (int)buf[4]; }
