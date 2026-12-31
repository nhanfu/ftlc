void back(unsigned char *p) { p[-2] = 1; p[-1] = 2; p[0] = 3; p[1] = 4; }
int main(void) { unsigned char b[8]; back(b + 4); return b[4]; }
