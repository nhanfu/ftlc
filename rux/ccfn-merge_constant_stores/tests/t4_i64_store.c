void f(long *p) { ((unsigned int *)p)[0] = 0x12345678u; ((unsigned int *)p)[1] = 0xdeadbeefu; }
int main(void) { long v[1]; f(v); return (int)v[0]; }
