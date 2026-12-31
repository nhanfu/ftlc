int f(int x) { if (x == 0xDEADBEEF) return 1; return 0; }
int main(void) { return f(5); }
