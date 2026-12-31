extern void sink0(void);
extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src) {
    union U { unsigned int w[2]; unsigned long l; } u;
    unsigned long t = *src;
    sink0();
    u.l = t;
    sink2(u.w[0], u.w[1]);
}
void sink0(void) {}
int main(void) { unsigned long s = 5; f(&s); return 0; }
