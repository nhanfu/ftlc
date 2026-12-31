int f(int x, int k) { int n = 0; if (k) { x = x + 1; } if (x < 0) { do { x <<= 1; n++; } while (x < 0); } return n; }
int main(void) { return f(-5, 1); }
