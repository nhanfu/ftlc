int f(int x) {
    unsigned int u = 4294967295u;
    long m = -1L;
    int a = x == -1 ? 0 : x + 0;
    int b = x * -1 + (-1);
    return a + b + (int)u + (int)m + (x != 0 ? 1 : 0);
}
int main(void) { return f(-1); }
