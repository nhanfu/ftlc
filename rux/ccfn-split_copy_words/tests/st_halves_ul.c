extern void sink2(unsigned int, unsigned int);
void f(unsigned int a, unsigned int b) {
    union U { unsigned int w[2]; unsigned long l; } u;
    u.l = (unsigned long)a | ((unsigned long)b << 32UL);
    sink2(u.w[0], u.w[1]);
}
int main(void) { f(1, 2); return 0; }
