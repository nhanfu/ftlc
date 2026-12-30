float g(float x, long long b) {
    double d = (double)x;
    double r = d * 1.5 + 0.1;
    double q = (double)b * 2.0;
    double t = 1234567.0 * 0.25;
    return (float)(r + q + t);
}
int main(void) { return (int)g(1.0f, 2); }
