float acc(float x, int n) {
    float s = 0.0f;
    int i;
    for (i = 0; i < n; i++) {
        double d = (double)x * 0.5;
        s = (float)(d + (double)s);
    }
    return s;
}
int main(void) { return (int)acc(2.0f, 5); }
