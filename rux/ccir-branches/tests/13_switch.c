int main(void) {
  int x = 3;
  int r = 0;
  switch (x) {
    case 1: r = 10; break;
    case 2:
    case 3: r = 30; break;
    case 5: r = 50; break;
    default: r = 99;
  }
  switch (r) {
    case 30: r += 5; break;
    default: r = 1;
  }
  return r;
}
