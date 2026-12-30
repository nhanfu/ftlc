int f(int n) { int s = 0; while (n > 0) { s += n; n--; } return s; }
int main(void) { return f(5); }
