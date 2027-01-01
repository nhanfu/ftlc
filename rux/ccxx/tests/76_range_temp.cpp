#include <cstdio>
#include <string>
#include <vector>
struct Bag {
    int a[4];
    int n;
    double *p;
    Bag() : a{4, 5, 6}, n(), p{} {}
    ~Bag() { printf("~"); }
    const int *begin() const { return a; }
    const int *end() const { return a + 4; }
};
static Bag bag() { return Bag(); }
static std::vector<std::string> names() { return {"ann", "bob", "cy"}; }
static int first_over(int low) {
    for (int x : bag())
        if (x > low)
            return x;
    return -1;
}
int main() {
    for (int x : bag())
        printf("%d", x);
    printf("|");
    printf("%d|", first_over(4));
    for (auto &s : names()) {
        if (s == "cy")
            break;
        printf("%s;", s.c_str());
    }
    Bag b;
    printf("|%d %d ", b.n, b.p == nullptr);
    return 0;
}
