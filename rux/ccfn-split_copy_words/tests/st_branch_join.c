extern void sink2(unsigned int, unsigned int);
void f(unsigned long *a, unsigned long *b, int c) {
    union U { unsigned int w[2]; unsigned long l; } u;
    unsigned long t;
    if (c) t = *a; else t = *b;
    u.l = t;
    sink2(u.w[0], u.w[1]);
}
int main(void) { unsigned long s = 5, d = 6; f(&s, &d, 1); return 0; }
