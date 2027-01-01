#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual string name() const { return "shape"; }
};
class Rect : public Shape {
    double w, h;
public:
    Rect(double w, double h) : w(w), h(h) {}
    double area() const override { return w * h; }
    string name() const override { return "rect"; }
};
class Circle : public Shape {
    double r;
public:
    explicit Circle(double r) : r(r) {}
    double area() const override { return 3.14159 * r * r; }
};
int main() {
    vector<Shape *> v;
    v.push_back(new Rect(2, 3));
    v.push_back(new Circle(1));
    v.push_back(new Rect(1, 1));
    sort(v.begin(), v.end(), [](const Shape *a, const Shape *b) { return a->area() < b->area(); });
    for (auto s : v)
        cout << s->name() << " " << s->area() << endl;
    double total = 0;
    for (const auto *s : v)
        total += s->area();
    cout << "total " << total << endl;
    for (auto s : v)
        delete s;
    return 0;
}
