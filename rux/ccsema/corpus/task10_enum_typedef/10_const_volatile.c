int main(void) {
  const volatile int cv = 3;
  const volatile char cc = 4;
  int x = cv + cc;
  return x + cv;
}
