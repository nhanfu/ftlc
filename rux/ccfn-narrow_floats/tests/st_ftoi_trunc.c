int t1(float x) {
    double d = (double)x * 3.0;
    return (int)d;
}
long t2(float x) {
    double d = (double)x + 0.5;
    return (long)d;
}
int main(void) { return t1(2.5f) + (int)t2(1.0f); }
