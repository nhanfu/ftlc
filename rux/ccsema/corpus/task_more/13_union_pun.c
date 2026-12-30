union U { int i; unsigned char c[4]; };
int main(void) { union U u; u.i = 0x12345678; return u.c[0] + u.c[3]; }
