extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src, unsigned char a, unsigned int b) {
    union U { unsigned int w[2]; unsigned long l; } u;
    u.l = *src;
    sink2(u.w[0], u.w[1]);
    u.l = (unsigned long)a | ((unsigned long)b << 32);
    sink2(u.w[0], u.w[1]);
}
int main(void) { unsigned long s = 5; f(&s, 1, 2); return 0; }
