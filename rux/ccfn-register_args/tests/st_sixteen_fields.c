struct C16 { char c[16]; };
int k(struct C16 x) { return x.c[0] + x.c[15]; }
int main(void) { struct C16 x; x.c[0] = 1; x.c[1] = 2; x.c[2] = 3; x.c[3] = 4; x.c[4] = 5; x.c[5] = 6; x.c[6] = 7; x.c[7] = 8; x.c[8] = 9; x.c[9] = 10; x.c[10] = 11; x.c[11] = 12; x.c[12] = 13; x.c[13] = 14; x.c[14] = 15; x.c[15] = 16; return k(x) + k(x); }
