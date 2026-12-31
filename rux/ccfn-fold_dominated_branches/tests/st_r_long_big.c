int f(long x) {
    if (x > 9223372036854775806L) {
        if (x == 9223372036854775807L) return 1;
        return 2;
    }
    if (x < -9223372036854775807L) {
        if (x < 0L) return 3;
        return 4;
    }
    return 0;
}
int main(void) { return f(9223372036854775807L); }
