float m1(float x, float y) {
    double a = (double)x;
    double b = (double)y;
    double r = a < b ? a : b;
    if (a == b) r = a * 2.0;
    return (float)r;
}
int main(void) { return (int)m1(1.0f, 2.0f); }
