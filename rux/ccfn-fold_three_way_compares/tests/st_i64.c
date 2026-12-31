long f(long a, long b) { return ((a > b) - (a < b)) == 0; }
int main(void) { return (int)f(1, 2); }
