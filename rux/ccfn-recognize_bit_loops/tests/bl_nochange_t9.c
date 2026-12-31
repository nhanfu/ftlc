int f(long long x) { int n = 0; if (x >= 0) { do { x <<= 1LL; n++; } while (x >= 0); } return n; }
int main(void) { return f(5); }
