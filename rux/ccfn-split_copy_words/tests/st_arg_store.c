extern void sink2(unsigned int, unsigned int);
void f(unsigned long x, unsigned long *src) {
    union U { unsigned int w[2]; unsigned long l; } u;
    union V { unsigned int w[2]; unsigned long l; } v;
    u.l = x;
    sink2(u.w[0], u.w[1]);
    v.l = *src;
    sink2(v.w[0], v.w[1]);
}
int main(void) { unsigned long s = 5; f(7, &s); return 0; }
