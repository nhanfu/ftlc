extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src) {
    union U { unsigned int w[2]; unsigned long l; } u;
    for (;;) {
        u.l = *src;
        sink2(u.w[0], u.w[1]);
        if (*src) break;
    }
}
int main(void) { unsigned long s = 0; f(&s); return 0; }
