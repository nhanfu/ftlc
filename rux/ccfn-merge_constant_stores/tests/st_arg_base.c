void put(unsigned char *p) { p[0] = 1; p[1] = 2; p[2] = 3; p[3] = 4; }
void put2(short *p) { p[0] = 7; p[1] = 8; }
int main(void) { unsigned char b[4]; short s[2]; put(b); put2(s); return b[3] + s[1]; }
