unsigned long f(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e) {
    return (d & e) | a | b | (c & 255);
}
int main(void) { return f(3, 4, 5, 6, 7) & 0xff; }
