int f(void) { return *(short *)"\xff\x7f"; }
int g(void) { return *(unsigned short *)"\xff\xff"; }
int h(void) { return *(unsigned int *)"\xff\xff\xff\xff"; }
long k(void) { return *(long *)"\x01\x00\x00\x80\x01\x00\x00\x80"; }
int main(void) { return f() + g() + h() + (int)k(); }
