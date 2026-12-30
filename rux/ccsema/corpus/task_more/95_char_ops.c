int main(void) { char a = -5; unsigned char b = 250; int x = (a >> 1) + (a & 15) + (~a); int y = (b >> 1) + (b ^ 3) + (b << 1); return x + y; }
