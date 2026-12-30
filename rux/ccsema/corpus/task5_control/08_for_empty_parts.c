int f(int n) { int i = 0; for (;;) { if (i >= n) break; i++; } return i; }
int main(void) { return f(4); }
