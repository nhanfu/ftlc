long g(void) {
    long s = 0;
    for (int i = 0; i < 10; i++) s += (long)(i * 3);
    return s;
}
int main(void) { return (int)g(); }
