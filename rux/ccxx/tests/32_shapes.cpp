#include <stdio.h>
struct Shape {
    virtual double area() const = 0;
    virtual const char *name() const { return "shape"; }
    virtual ~Shape() {}
    void describe() const { printf("%s %.2f\n", name(), area()); }
};
struct Rect : Shape {
    double w, h;
    Rect(double a, double b) : w(a), h(b) {}
    double area() const override { return w * h; }
    const char *name() const override { return "rect"; }
};
struct Square : Rect {
    Square(double s) : Rect(s, s) {}
    const char *name() const override { return "square"; }
};
struct Circle : Shape {
    double r;
    explicit Circle(double x) : r(x) {}
    double area() const override { return 3.14159265 * r * r; }
    const char *name() const override { return "circle"; }
};
int main() {
    Shape *list[4];
    list[0] = new Rect(2, 3);
    list[1] = new Square(2);
    list[2] = new Circle(1);
    Square sq(3);
    list[3] = &sq;
    double total = 0;
    for (int i = 0; i < 4; i++) { list[i]->describe(); total += list[i]->area(); }
    const Shape &ref = sq;
    printf("%.3f %s %s\n", total, ref.name(), ref.Shape::name());
    Rect r = sq;
    printf("%s %.1f\n", r.name(), r.area());
    for (int i = 0; i < 3; i++) delete list[i];
    return 0;
}
