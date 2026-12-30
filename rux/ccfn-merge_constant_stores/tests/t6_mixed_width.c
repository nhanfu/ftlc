void f(unsigned short *p) { p[0] = 0x0101; p[1] = 0; p[2] = 0; p[3] = 0; }
int main(void) { unsigned short b[4]; f(b); return b[0]; }
