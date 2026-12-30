struct P { int x; int y; };
struct Q { struct P p; int z; };
int main(void) {
    struct P p = {1, 2};
    struct Q q = {p, 3};
    struct P arr[2] = {{5, 6}, {7, 8}};
    return q.p.y + q.z + arr[1].x;
}
