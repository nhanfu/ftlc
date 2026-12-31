double g(int a, double b) {
    double d = b * 2.5;
    int x = a ? 1 : 0;
    if (x)
        return d + 1.0;
    return d - 1.0;
}
int main(void) { return (int)g(3, 4.0); }
