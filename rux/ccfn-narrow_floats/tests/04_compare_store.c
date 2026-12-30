float *p;
int k(float x, float y) {
    double a = (double)x * 2.0;
    double b = (double)y + 3.0;
    if (a < b) {
        p[0] = (float)(a - b);
        return 1;
    }
    return a == b;
}
int main(void) { return k(1.0f, 2.0f); }
