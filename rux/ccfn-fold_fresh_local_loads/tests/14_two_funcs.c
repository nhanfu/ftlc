int h14(int a) { return a * 3; }
long f14a(void) {
    int t[2];
    t[1] = 9;
    long x = *(long *)t;
    return x + h14(2);
}
int f14b(int c) {
    unsigned char b[4];
    b[0] = 7;
    return *(int *)b + c;
}
int main(void) { return (int)(f14a() + f14b(1)); }
