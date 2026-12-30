int main(void) {
  int r = 0;
  for (int i = 0; i < 5; i++) {
    switch (i) {
      case 0: r += 1; break;
      case 1:
      case 2: r += 10; break;
      case 3: r += 100;
      default: r += 7;
    }
  }
  return r & 255;
}
