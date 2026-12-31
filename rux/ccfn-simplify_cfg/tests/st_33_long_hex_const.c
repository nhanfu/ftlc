int f(long x) { if (x == 0x123456789ABCDEF0L) return 1; return 0; }
int main(void) { return f(5L); }
