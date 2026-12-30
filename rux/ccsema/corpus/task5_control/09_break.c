int f(int n) { int i; for (i = 0; i < 100; i++) if (i == n) break; return i; }
int main(void) { return f(7); }
