int f(int n) { int s = 0; do { s += n; n--; } while (n > 0); return s; }
int main(void) { return f(5); }
