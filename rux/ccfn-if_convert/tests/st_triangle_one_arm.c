int f(int c, int x) { int r = x; if (c & 1) r = x + 9; return r * 2; }
int main(void) { return f(3, 4); }
