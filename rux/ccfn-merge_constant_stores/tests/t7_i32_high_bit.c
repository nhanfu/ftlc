void f(unsigned char *p) { p[0] = 0xEF; p[1] = 0xBE; p[2] = 0xAD; p[3] = 0xDE; }
int main(void) { unsigned char b[4]; f(b); return b[0]; }
