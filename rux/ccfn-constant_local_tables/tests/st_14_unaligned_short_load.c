int f(int i) {
  const int a[2] = {0x01020304, 0x05060708};
  const char *c = (const char *)a;
  return *(const short *)(c + (i & 3));
}
int main(void) { return f(1); }
