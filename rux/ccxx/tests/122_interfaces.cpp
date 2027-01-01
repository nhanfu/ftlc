// one base with data and further bases that only add methods (interfaces and mixins)
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
struct Printable {
    virtual std::string text() const = 0;
    virtual ~Printable() = default;
};
struct Shape {
    std::string name;
    Shape(std::string n) : name(n) {}
    virtual double area() const = 0;
    virtual ~Shape() = default;
};
struct Counted {
    void hello() const { printf("hi "); }
};
struct Sized {
    virtual int size() const = 0;
};
struct Named {
    virtual const char *name() const = 0;
    virtual ~Named() {}
};
struct Both : Sized, Named {
    int size() const override { return 7; }
    const char *name() const override { return "both"; }
};
void describe(const Named *n) { printf("%s ", n->name()); }
class Circle : public Shape, public Printable, public Counted {
    double r;
  public:
    Circle(double r) : Shape("circle"), r(r) {}
    double area() const override { return 3 * r * r; }
    std::string text() const override { return name + " " + std::to_string((int)r); }
    ~Circle() override { printf("~circle "); }
};
class Label : public Printable {
    std::string s;
  public:
    Label(const char *p) : s(p) {}
    std::string text() const override { return s; }
};
void show(const Printable &p) { printf("%s, ", p.text().c_str()); }
int main() {
    {
        std::vector<std::unique_ptr<Printable>> v;
        v.push_back(std::make_unique<Circle>(2));
        v.push_back(std::make_unique<Label>("lab"));
        for (const auto &p : v) show(*p);
        printf("\n");
    }
    printf("\n");
    Circle c(3);
    Shape *s = &c;
    Printable *pr = &c;
    Both k;
    Sized *z = &k;
    describe(&k);
    printf("%d\n", z->size());
    c.hello();
    printf("%.0f %s %s\n", s->area(), pr->text().c_str(), c.name.c_str());
}
