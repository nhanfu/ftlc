int ext(void);
int g1(unsigned x) { return x < 1 ? 7 : 9; }
int g2(unsigned x) { return x >= 1 ? 7 : 9; }
int g3(int x) { return x - 3 == 0; }
int main(void) { unsigned a = ext(); int b = ext(); return g1(a) + g2(a) + g3(b); }
