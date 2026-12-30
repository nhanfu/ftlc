#include <stdio.h>
struct vec { double x, y; };
struct box { struct vec lo, hi; int tag[3]; };
static struct vec add(struct vec a, struct vec b) {
    struct vec r = {a.x + b.x, a.y + b.y};
    return r;
}
static struct box grow(struct box b, double by) {
    b.hi.x += by;
    b.hi.y += by;
    b.tag[1] = 99;
    return b;
}
int main(void) {
    struct vec v = add((struct vec){1.5, 2}, (struct vec){0.25, -1});
    printf("%.2f %.2f\n", v.x, v.y);
    struct box b = {{0, 0}, {1, 1}, {1, 2, 3}};
    struct box c = grow(b, 4.0);
    printf("%.1f %.1f %d %d\n", c.hi.x, c.hi.y, c.tag[1], b.tag[1]);
    struct box d = c;
    d.tag[0] = -1;
    printf("%d %d %d\n", d.tag[0], c.tag[0], sizeof d == sizeof c);
    return 0;
}
