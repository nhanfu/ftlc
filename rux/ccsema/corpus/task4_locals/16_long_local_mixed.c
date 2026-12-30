long f(int a) { long x = a; x += a; x = x * 1000000; return x; }
int main(void) { return (int)f(2); }
