double ext2(double a, double b);
float c1(float x) {
    double y = (double)x * 1.5;
    double z = ext2(y, (double)x);
    return (float)z;
}
int main(void) { return (int)c1(1.0f); }
