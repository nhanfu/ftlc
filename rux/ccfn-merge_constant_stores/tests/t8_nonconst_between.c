void f(unsigned char *p, unsigned char v) { p[0] = 1; p[1] = 2; p[2] = v; p[3] = 4; p[4] = 5; p[5] = 6; p[6] = 7; p[7] = 8; p[8] = 9; }
int main(void) { unsigned char b[9]; f(b, 3); return b[0]; }
