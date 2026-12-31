extern void sink1(unsigned long);
extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src, unsigned long *dst) {
    union U { unsigned int w[2]; unsigned long l; } u;
    union V { unsigned int w[2]; unsigned long l; } v;
    u.l = *src;
    sink1(u.l);
    sink2(u.w[0], u.w[1]);
    v.l = *dst;
    sink2(v.w[0], v.w[1]);
}
int main(void) { unsigned long s = 5, d = 6; f(&s, &d); return 0; }
