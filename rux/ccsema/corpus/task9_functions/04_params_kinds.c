char cfun(char a, unsigned char b, short c, unsigned short d) { return a + b + c + d; }
long lfun(long a, unsigned long b, long long c) { return a + b + c; }
int main(void) { char c = cfun(1, 2, 3, 4); long l = lfun(5, 6, 7); return (int)(c + l); }
