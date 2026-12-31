extern void sinkf(float, float);
void f(unsigned long *src) {
    union U { float f[2]; unsigned long l; } u;
    u.l = *src;
    sinkf(u.f[0], u.f[1]);
}
int main(void) { unsigned long s = 5; f(&s); return 0; }
