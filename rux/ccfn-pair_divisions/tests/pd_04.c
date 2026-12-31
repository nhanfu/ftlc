int f(int a) { return a / 7 + a % 7; }
unsigned g(unsigned a) { return (a / 3) * (a % 3); }
int h(int a, int b, int c) { int q = a / c; int m = a % b; return q + m; }
int main(void) { return f(100) + (int)g(50) + h(9, 4, 2); }
