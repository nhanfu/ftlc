int printf(const char *fmt, ...);
int f(int x) {
  switch (x) {
    case 50: return 500;
    case -3: return -30;
    case 7: return 70;
    case 0: return 0;
    case 100: return 1000;
    case 2: return 20;
    case -100: return -1000;
    case 3: return 30;
    default: return 1;
  }
}
int nodef(int x) {
  int r = 5;
  switch (x) {
    case 1: r = 11; break;
    case 2: r = 22;
    case 3: r = 33; break;
  }
  return r + 100;
}
int main(void) {
  int s = 0;
  for (int i = -105; i <= 105; i += 1) {
    int v = f(i);
    if (i == -100 || i == -3 || i == -1 || i == 0 || i == 2 || i == 3 || i == 7 || i == 50 || i == 100)
      printf("%d:%d ", i, v);
    if (i % 7 == 0) s += v;
  }
  s += nodef(0) + nodef(1) + nodef(2) + nodef(3) + nodef(4);
  printf("| %d\n", s);
  return s & 127;
}
