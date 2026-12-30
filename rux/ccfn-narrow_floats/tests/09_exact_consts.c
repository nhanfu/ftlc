float ec(float x) {
    double a = (double)x * 0.1;
    double b = a + 1.4012984643248171e-45;
    double c = b + 3.4028234663852886e+38 * 0.5;
    double d = c + 16777217.0 * 0.5;
    double e = d * 0.30000001192092896;
    return (float)(e + 2.5);
}
int main(void) { return (int)ec(1.0f); }
