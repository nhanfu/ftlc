void idx(unsigned char *p, int k) { p[k] = 9; p[k + 1] = 8; p[k + 2] = 7; }
void fixed(unsigned char *p) { p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; p[8] = 8; }
int main(void) { unsigned char b[12]; idx(b, 2); fixed(b); return b[5]; }
