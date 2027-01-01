#include <cstdio>
struct Shape {
    virtual double area() const = 0;
    virtual ~Shape() = default;
};
struct Circle final : Shape {
    double r;
    explicit Circle(double r) : r{r} {}
    double area() const override { return 3.14 * r * r; }
};
struct Rect : Shape {
    double w, h;
    Rect(double w, double h) : w{w}, h{h} {}
    double area() const override { return w * h; }
};
struct Matrix {
    int r, c;
    double *a;
    Matrix(int r, int c) : r(r), c(c), a(new double[r * c]()) {}
    Matrix(const Matrix &o) : r(o.r), c(o.c), a(new double[o.r * o.c]) {
        for (int i = 0; i < r * c; i++)
            a[i] = o.a[i];
    }
    ~Matrix() { delete[] a; }
    double &operator()(int i, int j) { return a[i * c + j]; }
    double operator()(int i, int j) const { return a[i * c + j]; }
    Matrix operator*(const Matrix &o) const {
        Matrix p(r, o.c);
        for (int i = 0; i < r; i++)
            for (int j = 0; j < o.c; j++) {
                double s = 0;
                for (int k = 0; k < c; k++)
                    s += (*this)(i, k) * o(k, j);
                p(i, j) = s;
            }
        return p;
    }
};
int main() {
    Shape *s[] = {new Circle(1), new Rect(2, 3)};
    double sum = 0;
    for (auto *p : s) {
        sum += p->area();
        delete p;
    }
    printf("%.2f\n", sum);
    Matrix A(2, 2);
    A(0, 0) = 1;
    A(0, 1) = 2;
    A(1, 0) = 3;
    A(1, 1) = 4;
    Matrix B = A * A;
    printf("%.0f %.0f %.0f %.0f\n", B(0, 0), B(0, 1), B(1, 0), B(1, 1));
    int a = 1, b = 2;
    int *ps[] = {&a, &b};
    for (const auto *const &p : ps)
        printf("%d", *p);
    int n = 3;
    double *d = new double[n * 2]();
    int *e = new int[n]{};
    int *f = new int[n]{1, 2};
    printf(" %.0f%d %d%d%d\n", d[5], e[2], f[0], f[1], f[2]);
    delete[] d;
    delete[] e;
    delete[] f;
    return 0;
}
