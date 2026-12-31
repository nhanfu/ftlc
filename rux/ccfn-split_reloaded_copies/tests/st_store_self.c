union U { unsigned char b[8]; long l; };
extern void sink(long *);
void f(unsigned char a, unsigned char c) {
    union U u;
    u.b[0] = a;
    u.b[1] = c;
    u.l = u.l;
    sink((long *)&u);
}
int main(void) { f(1, 2); return 0; }
