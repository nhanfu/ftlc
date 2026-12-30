struct point {
    int x;
    int y;
};

struct rect {
    struct point lo;
    struct point hi;
    char tag;
};

int area(struct rect r) {
    return (r.hi.x - r.lo.x) * (r.hi.y - r.lo.y);
}

int main(void) {
    struct rect r;
    r.lo.x = 0;
    r.lo.y = 0;
    r.hi.x = 4;
    r.hi.y = 5;
    return area(r);
}
