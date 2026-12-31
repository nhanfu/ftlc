int f(int a, int b, int c) { int s = 0; if (c > 0) { s = a / b; if (c > 1) s += 2; } else { s = 3; } return s + a % b; }
int g(int *p, int n, int d) { int acc = 0; for (int i = 0; i < n; i++) { if (p[i] > 0) acc += p[i] / d; } return acc + (p[0] % d); }
int main(void) { int p[3] = {4, 9, 16}; return f(20, 3, 2) + g(p, 3, 2); }
