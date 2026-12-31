extern void sink2(unsigned int, unsigned int);
void f(unsigned int a, int b) {
    union U { unsigned int w[2]; unsigned long l; } u;
    u.l = (unsigned long)a | ((unsigned long)(long)b << 32);
    sink2(u.w[0], u.w[1]);
}
int main(void) { f(1, -2); return 0; }
