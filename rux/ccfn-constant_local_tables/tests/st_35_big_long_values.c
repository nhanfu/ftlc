long f(int i) {
  const long t[2] = {-1L, 0x8000000012345678L};
  return t[i & 1];
}
int main(void) { return (int)f(1); }
