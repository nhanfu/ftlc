void f(unsigned char *p) { p[0] = 1; p[1] = 2; p[2] = 3; p[3] = 4; p[4] = 5; p[5] = 6; p[6] = 0x80; p[7] = 0xFF; p[8] = 0; p[9] = 0; }
int main(void) { unsigned char b[10]; f(b); return b[0]; }
