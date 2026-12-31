int f(int a, int b) { int x = 0; for (int i = 0; i < 3; i++) { x += a / b; x += a % b; } return x; }
int g(int a, int b, int c) { int r = 0; if (a > 0) { if (b > 0) r = a / c; } r += a % c; return r; }
int main(void) { return f(20, 6) + g(9, 1, 4); }
