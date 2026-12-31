int f(int x) { int n = 0; for (int i = 0; x >= 0; i++) { x <<= 1; n += i; } return n; }
int main(void) { return f(3); }
