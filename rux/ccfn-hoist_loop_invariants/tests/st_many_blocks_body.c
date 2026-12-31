int g;
int f(int n, int *p, int c) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (c == 1) t += *p + 1; else t += i * 1;
    if (c == 2) t += *p + 2; else t += i * 2;
    if (c == 3) t += *p + 3; else t += i * 3;
    if (c == 4) t += *p + 4; else t += i * 4;
    if (c == 5) t += *p + 5; else t += i * 5;
    if (c == 6) t += *p + 6; else t += i * 6;
    if (c == 7) t += *p + 7; else t += i * 7;
    if (c == 8) t += *p + 8; else t += i * 8;
    if (c == 9) t += *p + 9; else t += i * 9;
    if (c == 10) t += *p + 10; else t += i * 10;
  }
  return t;
}
int main(void) { int x = 2; return f(4, &x, 3); }
