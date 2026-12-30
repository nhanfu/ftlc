int ext(void);
int f1(int x) { return x == x; }
int f2(int x) { return x != x; }
int f3(int x, int y) { return (x & 0xF0) == 0x10 ? y : 0; }
int main(void) { int a = ext(), b = ext(); return f1(a) + f2(a) + f3(a, b); }
