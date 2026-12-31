int f(void) { int s = 0; for (int i = 0; i < 10; i++) s += i * i; return s; }
int g(void) { unsigned h = 2166136261u; for (int i = 0; i < 40; i++) h = (h ^ (unsigned)i) * 16777619u; return (int)(h % 1000); }
long h(void) { long a = 1, b = 1; for (int i = 0; i < 30; i++) { long t = a + b; a = b; b = t; } return b; }
int w(int x) { int s = 0; for (int i = -5; i != 5; i++) s += i / 3 + (i >> 1) + i % 4; return s + x; }
int d(int x) { for (int i = 0; i < 1000; i++) x++; return x; }
void e(int n) { for (int i = 0; i != n; i++) {} }
int e2(void) { int k = 0; for (int i = 0; i < 100000; i++) k = i; return 3; }
int main(void) { e(4); return (f() + g() + (int)(h() % 97) + w(1) + d(2) + e2()) & 127; }
