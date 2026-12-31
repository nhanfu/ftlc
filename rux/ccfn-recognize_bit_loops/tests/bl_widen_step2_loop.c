long f(int x) { long n = 0; while (x >= 0) { x <<= 1; n += 2; } return n; }
int main(void) { return (int)f(3); }
