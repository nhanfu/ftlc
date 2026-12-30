int f(int a, int b) { int r = 0; if (a) { if (b) r = 3; else r = 2; } else r = 1; return r; }
int main(void) { return f(1, 0); }
