int f(int x) { if (x > 10) __builtin_unreachable(); return x + 1; }
int g(int x, int y) { if (y) { if (x) __builtin_unreachable(); else __builtin_unreachable(); } return 2; }
int h(int x) { int r = 0; while (x--) { if (x == 100) __builtin_unreachable(); r += x; } return r; }
int main(void) { return f(1) + g(0, 0) + h(4); }
