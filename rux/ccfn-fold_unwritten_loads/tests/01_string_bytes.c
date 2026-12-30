const char *s(void) { return "hello"; }
char g(void) { return "world"[2]; }
int h(void) { return "abc"[1] + 1; }
long k(void) { return *(long *)"abcdefgh"; }
unsigned char u(void) { return (unsigned char)"\xff"[0]; }
int main(void) { return g() + h() + (int)k() + u() + (s() != 0); }
