int f(int a, int b) { int n = 0; while (a > 0 && b > 0) { a--; b -= 2; n++; } return n; }
int main(void) { return f(5, 7); }
