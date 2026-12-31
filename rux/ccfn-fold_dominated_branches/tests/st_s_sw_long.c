long f(long x) {
    switch (x) {
    case 1000000000000L:
        if (x > 999999999999L) return 1L;
        return 2L;
    case -5L:
        if (x < -4L) return 3L;
        return 4L;
    }
    return 0L;
}
int main(void) { return (int)f(-5L); }
