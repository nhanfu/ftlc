float g(float x, int c) {
    double k = 0.1;
    double d = (double)x * k;
    double e = c ? d : 0.3;
    return (float)(e + 1.0);
}
int main(void) { return (int)g(2.0f, 1); }
