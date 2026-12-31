volatile long sink;
long f(long a) { return (a % 1024L) == 0 ? 3 : 4; }
int main(void) { return (int)f(8); }
