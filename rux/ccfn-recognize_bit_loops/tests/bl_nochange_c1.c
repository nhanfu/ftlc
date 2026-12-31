int f(int x) { int n = 0; do { x <<= 1; n++; } while (x >= 0); return n; }
int main(void) { return f(3); }
