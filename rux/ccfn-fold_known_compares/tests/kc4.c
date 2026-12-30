int ext(void);
int k1(int a) { return a < 0 ? 1 : 2; }
int k2(int a) { return a >= 0 ? 3 : 4; }
int k3(unsigned char c) { return (int)c < 0 ? 5 : 6; }
int main(void) { int a = ext(); unsigned char c = (unsigned char)ext(); return k1(a) + k2(a) + k3(c); }
