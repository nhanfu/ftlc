void neg(signed char *p) { p[0] = -1; p[1] = -128; p[2] = -2; p[3] = 127; }
int main(void) { signed char b[4]; neg(b); return b[1]; }
