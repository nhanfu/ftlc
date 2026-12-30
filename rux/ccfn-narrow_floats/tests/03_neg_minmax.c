float h(float x, float y) {
    double a = -(double)x;
    double m = a < (double)y ? a : (double)y;
    double n = m > 0.5 ? m : 0.5;
    return (float)(n * 0.25);
}
int main(void) { return (int)h(3.0f, 4.0f); }
