extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src) {
    union U { unsigned int w[2]; unsigned long l; } u;
    u.l = 0x8000000080000001UL;
    sink2(u.w[0], u.w[1]);
    u.l = *src;
    sink2(u.w[0], u.w[1]);
    u.l = 0xFFFFFFFF00000000UL;
    sink2(u.w[0], u.w[1]);
    u.l = (unsigned long)-2147483648LL;
    sink2(u.w[0], u.w[1]);
    u.l = 0;
    sink2(u.w[0], u.w[1]);
}
int main(void) { unsigned long s = 5; f(&s); return 0; }
