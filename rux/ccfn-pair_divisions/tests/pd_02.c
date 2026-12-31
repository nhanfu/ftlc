int f(int a, int b) { int q = a / b; int r = a % b; return q * 3 + r; }
unsigned g(unsigned a, unsigned b) { unsigned q = a / b; return q + (a % b); }
long h(long a, long b) { long x = (a / b) + 1; return x - (a % b); }
int main(void) { return f(17, 5) + (int)g(9, 2) + (int)h(40, 7); }
