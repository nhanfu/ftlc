unsigned long buf[4];
void f(unsigned lo) {
  buf[0] = (unsigned long)lo | 0ull;
}
int main(void) { f(3); return (int)buf[0]; }
