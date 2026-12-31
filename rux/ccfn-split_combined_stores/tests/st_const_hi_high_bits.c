unsigned long buf[4];
void f(unsigned lo) {
  buf[3] = (unsigned long)lo | 0xabcdef0100000000ull;
}
int main(void) { f(9); return (int)buf[3]; }
