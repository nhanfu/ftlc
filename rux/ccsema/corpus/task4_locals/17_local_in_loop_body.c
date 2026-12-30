int f(int n) { int s = 0; for (int i = 0; i < n; i++) { int t = i * i; s += t; } return s; }
int main(void) { return f(4); }
