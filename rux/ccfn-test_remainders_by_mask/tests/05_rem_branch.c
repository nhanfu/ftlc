int f(int a) {
  if (a % 32 == 0) return 1;
  return 0;
}
int main(void) { return f(33); }
