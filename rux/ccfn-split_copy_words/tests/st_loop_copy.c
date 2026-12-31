extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src, int n) {
    union U { unsigned int w[2]; unsigned long l; } u;
    for (int i = 0; i < n; i++) {
        u.l = src[i];
        sink2(u.w[0], u.w[1]);
    }
}
int main(void) { unsigned long s[3] = {1, 2, 3}; f(s, 3); return 0; }
