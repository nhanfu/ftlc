double mm(float x) {
    double a = x < 1.0f ? (double)x : 1.0;
    double b = a > 0.1 ? a : 0.1;
    return b;
}
float mm2(float x) {
    double m = (double)x;
    if (m > 3.0) m = 3.0;
    if (m < -3.0) m = -3.0;
    return (float)m;
}
int main(void) { return (int)mm(0.5f) + (int)mm2(7.0f); }
