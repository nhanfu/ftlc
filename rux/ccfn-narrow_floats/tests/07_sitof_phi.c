float w(int n, float x) {
    double v = (double)x;
    double r = (n > 3) ? v : 2.5;
    double q = (double)n;
    return (float)(r * q + 0.125);
}
int main(void) { return (int)w(4, 1.0f); }
