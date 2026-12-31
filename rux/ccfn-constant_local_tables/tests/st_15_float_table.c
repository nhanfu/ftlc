float f(int i) {
  const float t[4] = {1.5f, 2.5f, 3.5f, 4.5f};
  return t[i & 3];
}
int main(void) { return (int)f(2); }
