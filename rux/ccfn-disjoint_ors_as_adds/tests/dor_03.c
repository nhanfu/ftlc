unsigned char buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
int f(int i, int x) { return (buf[i] & 15) | (x << 4); }
int g(int i, int x) { return (buf[i] & 3) | (x << 2); }
int h(unsigned char *p, int x) { return (p[0] & 3) | (x << 2) | (p[1] << 2); }
int main(void) { return f(2, 3) + g(4, 5) + h(buf, 7); }
