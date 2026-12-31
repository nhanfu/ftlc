long g(void) {
    long s = 0;
    for (int i = 2147483640; i < 2147483647; i++) s += i;
    return s;
}
int main(void) { return (int)(g() & 1); }
