extern "C" int printf(const char *fmt, ...);

struct Shape {
    static int count;
    static const int SIDES = 4;
    int id = 7;
    int scale{2};
    Shape() { ++count; id = id + count; }
    virtual int area() const = 0;
    virtual void describe() const { printf("shape %d\n", id); }
    virtual ~Shape() = default;
    static int made() { return count; }
};
int Shape::count = 0;

struct Square : Shape {
    int side;
    Square(int s = 3) : side(s) {}
    int area() const override { return side * side * scale / 2; }
};

struct Rect : Shape {
    int w, h = 5;
    Rect(int a, int b = 2) : w(a) { h = b; }
    int area() const override { return w * h; }
    void describe() const override { printf("rect %dx%d %d\n", w, h, id); }
};

class Counter {
    static int live;
    int step = 1;
public:
    static const int BASE = 100;
    int value = BASE;
    void bump(int by = 1) { value += by * step; }
    static void add() { live += BASE; }
    static int total();
    int peek() const { return live + SIZE; }
    static const int SIZE = 8;
};
int Counter::live = 5;
int Counter::total() { return live; }

struct Plain {
    int a = 1;
    int b = a + 2;
    char tag = 'x';
};

int sum3(int a, int b = 10, int c = 100) { return a + b + c; }
int next_id() { static int n = 0; return ++n; }
int stamp(int v = next_id()) { return v; }

static void show(const Shape &s) { s.describe(); printf("area %d\n", s.area()); }

int main() {
    Square a, b(4);
    Rect r(6), q(2, 9);
    show(a);
    show(b);
    show(r);
    show(q);
    printf("%d %d %d\n", Shape::count, Shape::made(), a.made());
    printf("%d %d\n", Shape::SIDES, Square::SIDES);
    Counter c;
    c.bump();
    c.bump(5);
    Counter::add();
    c.add();
    printf("%d %d %d %d\n", c.value, Counter::total(), c.peek(), Counter::BASE + Counter::SIZE);
    Plain p;
    printf("%d %d %c\n", p.a, p.b, p.tag);
    printf("%d %d %d\n", sum3(1), sum3(1, 2), sum3(1, 2, 3));
    int x = stamp(), y = stamp(), z = stamp(50), w = stamp();
    printf("%d %d %d %d\n", x, y, z, w);
    return Shape::count;
}
