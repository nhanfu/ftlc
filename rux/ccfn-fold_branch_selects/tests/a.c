int f(int a, int b) { int t = a < b ? 1 : 0; if (t) return 7; return 9; }
int g(int a, int b) { if ((a < b) ? 0 : 1) return 7; return 9; }
int h(int a, int x, int y) { int c = a > 3; int v = c ? x : y; if (c) return v + 1; return v + 2; }
int k(int a) { int c = a != 0; int r; if (c) r = c ? 5 : 6; else r = c ? 7 : 8; return r; }
int main(void) { return f(1, 2) + g(1, 2) + h(5, 1, 2) + k(1); }
