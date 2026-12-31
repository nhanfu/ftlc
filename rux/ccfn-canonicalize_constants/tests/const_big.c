long g(long a, long b) {
    long t = 0;
    if (a > b) {
        t = a * 1000003L + 7L;
        if (t > 9)
            t = t - 7L;
    } else {
        t = b * 1000003L + 7L;
    }
    return t + 1000003L + 7L;
}
int main(void) { return (int)g(3, 4); }
