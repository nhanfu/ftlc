int main(void) { long a = -2147483648; unsigned long b = 9223372036854775808UL; int c = 0x80000000; return (a < 0) + (b > 0) + (c < 0) + (int)(a + 1); }
