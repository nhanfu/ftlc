static const int k = 8;
int f(void) { return k * 2 + *(const short *)&k; }
int main(void) { return f(); }
