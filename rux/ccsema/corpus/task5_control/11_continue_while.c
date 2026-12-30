int f(int n) { int s = 0; while (n > 0) { n--; if (n == 2) continue; s++; } return s; }
int main(void) { return f(5); }
