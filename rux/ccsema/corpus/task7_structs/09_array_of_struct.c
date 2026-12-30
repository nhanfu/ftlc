struct P { int x; int y; };
int main(void) {
    struct P arr[2];
    arr[1].y = 5;
    struct P *p = &arr[0];
    p->x = 6;
    return arr[1].y + p->x;
}
