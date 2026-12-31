int printf(const char *, ...);
int main(void) {
    double inf = 1.0 / 0.0;
    double ninf = -1.0 / 0.0;
    printf("%f %f\n", inf, ninf);
    return 0;
}
