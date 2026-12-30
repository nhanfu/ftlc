float f1(float x, float y) {
    double a = (double)x;
    double b = (double)y;
    double r = a * b + 1.5;
    return (float)r;
}
int main(void) { return (int)f1(1.0f, 2.0f); }
