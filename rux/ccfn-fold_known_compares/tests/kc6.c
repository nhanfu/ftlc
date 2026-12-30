int ext(void);
int n1(int x) { return x + 1 == x; }
int n2(int x, int y) { return (y - x) < 0; }
int main(void) { int a = ext(), b = ext(); return n1(a) + n2(a, b); }
