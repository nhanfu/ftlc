extern void sink2(unsigned int, unsigned int);
void f(unsigned int a, unsigned long *src) {
    union U { unsigned int w[2]; unsigned long l; } u;
    u.w[0] = a;
    u.l = *src;
    sink2(u.w[0], u.w[1]);
}
int main(void) { unsigned long s = 5; f(1, &s); return 0; }
