void f(unsigned char *p) { p[0] = 1; p[1] = 0; p[2] = 0; p[3] = 0; }
int main(void) { unsigned char b[4]; f(b); return b[0]; }
