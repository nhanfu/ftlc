long buf[4];
extern void h(void);
void f(long *p) {
    long x = *p;
    h();
    *p = x;
}
int main(int argc, char **argv) {
    f(buf);
    return 0;
}
void h(void) { buf[1] = 5; }
