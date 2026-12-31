int f(int x) { int n = 0; while (x >= 0) { x <<= 1; n++; } return n; }
int main(void) { return f(3); }
