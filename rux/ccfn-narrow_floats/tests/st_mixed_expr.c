float mx(float x, double y) {
    double t = (double)x * y + (double)x;
    float u = x * 2.0f;
    return (float)(t + (double)u);
}
int main(void) { return (int)mx(1.0f, 0.5); }
