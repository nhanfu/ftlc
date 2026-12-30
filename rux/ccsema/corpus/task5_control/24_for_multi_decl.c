int f(int n) { int s = 0; for (int a = 0, b = n; a < b; a++, b--) s += a * b; return s; }
int main(void) { return f(5); }
