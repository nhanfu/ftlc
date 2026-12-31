unsigned char g(int i) {
  const unsigned char t[5] = {200, 1, 255, 0, 128};
  return t[i % 5];
}
int main(void) { return g(3) + g(2); }
