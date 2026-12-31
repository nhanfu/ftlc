long f(long x) {
    if (x == 3L) {
        if (x < 5L) return 1L;
        return 2L;
    }
    if (x > 100L) {
        if (x >= 101L) return 3L;
        return 4L;
    }
    return 0L;
}
int main(void) { return (int)f(3L); }
