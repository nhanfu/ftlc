static long a[3000];
void f(long v) { for (long i = 0; i < 2999; i++) a[i] = v; }
int main(void) { f(0x0102030405060708L); return (int)(a[0] + a[2998] + a[2999]) & 63; }
