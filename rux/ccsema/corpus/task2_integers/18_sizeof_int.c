long f(int x) { return sizeof(x) + sizeof(long) + x; }
int main(void) { return (int)f(1); }
