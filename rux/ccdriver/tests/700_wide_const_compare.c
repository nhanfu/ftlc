/* constants wider than 32 bits compared with narrow ones after mem2reg: the comparison is 64-bit */
int printf(const char *, ...);
static int f1(void) { long u = 256, v = 17L << 31; return (u < v) + (u == v) * 2 + ((unsigned long)u > (unsigned long)v) * 4 + (u > v) * 8; }
static int f2(void) { long u = 0x100000000L; if (u == 0) return 1; if (u < 5) return 2; if (u) return 3; return 4; }
static int f3(void) { long u = 0, v = 0x700000000L; int r = 0; for (int i = 0; i < 3; i++) { if (u < v) r += 1; if (u == v) r += 10; u += 1; } return r; }
static int f4(int k) { long u = 0x200000000L, v = 1; long w = k ? u : v; return (w > 100) + (w == 0) * 2 + (u != v) * 4 + (v >= u) * 8; }
static int f5(void) { unsigned long u = 0xffffffff00000000UL; return (u == 0) + (u > 1) * 2 + ((long)u < 0) * 4 + (u <= 0xffffffffUL) * 8; }
static int f6(void) { long u = 0x80000000L; int a = u > 0; int b = u == -2147483648L; switch (u) { case 0x80000000L: return 10 + a + b * 100; case 0: return 20; default: return 30; } }
static int f7(void) { long s = 0; for (long i = 0x7ffffff0L; i < 0x80000010L; i++) s++; return (int)s; }
static int f8(void) { long u = 0x300000000L; int r = 0; while (u > 0) { r++; u -= 0x100000000L; } return r; }
static int f9(void) { long a[4] = {0x100000000L, 0, 1, 2}; int r = 0; for (int i = 0; i < 4; i++) if (a[i]) r += 1 << i; return r; }
static long f10(void) { long u = 0x100000000L; return (u && 1) + (!u) * 2 + (u ? 4 : 8); }
int main(void) { printf("%d %d %d %d %d %d %d %d %d %d %ld\n", f1(), f2(), f3(), f4(0), f4(1), f5(), f6(), f7(), f8(), f9(), f10()); return 0; }
