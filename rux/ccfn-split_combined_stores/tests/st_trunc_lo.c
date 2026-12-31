unsigned long buf[4];
void f(unsigned long x) {
  buf[3] = (unsigned long)(unsigned)x | 0x5500000000ull;
}
int main(void) { f(123456789ull); return (int)buf[3]; }
