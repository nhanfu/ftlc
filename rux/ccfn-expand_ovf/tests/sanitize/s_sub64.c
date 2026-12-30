long sub64(long a, long b) { return a - b; }
int main(void) { return (int)(sub64(5, 3) & 127); }
