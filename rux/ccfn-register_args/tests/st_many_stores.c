struct C16 { char c[16]; };
int k(struct C16 x) { return x.c[0] + x.c[15]; }
int main(void) { struct C16 x; for (int i = 0; i < 16; ++i) x.c[i] = (char)i; return k(x); }
