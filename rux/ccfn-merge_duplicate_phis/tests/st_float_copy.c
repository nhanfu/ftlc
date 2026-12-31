double f(double a, double b, int n) {
    double x = a, y = a;
    while (n > 0) {
        x = b;
        y = b;
        n--;
    }
    return x + y;
}
int main(void) { return (int)f(1.0, 2.0, 3); }
