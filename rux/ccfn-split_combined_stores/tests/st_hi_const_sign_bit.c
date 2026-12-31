unsigned long buf[4];
void f(unsigned lo, int i) {
  buf[i] = (unsigned long)lo | 0x8000000000000000ull;
}
int main(void) { f(5, 2); return (int)buf[2]; }
