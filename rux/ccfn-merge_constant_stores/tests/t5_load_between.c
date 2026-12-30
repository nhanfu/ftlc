void f(unsigned char *p, int *q) {
    p[0] = 7; p[1] = 8;
    *q = p[0];
    p[2] = 9; p[3] = 10;
}
int main(void) { unsigned char b[4]; int r; f(b, &r); return r; }
