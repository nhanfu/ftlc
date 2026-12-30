#include <stdio.h>
struct cfg { int width, height; const char *title; double scale; };
enum color { RED, GREEN = 5, BLUE };
int main(void) {
    struct cfg c = {.title = "win", .height = 480, .width = 640};
    struct cfg d = {.scale = 1.5};
    int arr[6] = {[1] = 10, [4] = 40};
    printf("%d %d %s %.1f\n", c.width, c.height, c.title, c.scale);
    printf("%d %s %.1f\n", d.width, d.title ? d.title : "(null)", d.scale);
    printf("%d %d %d %d\n", arr[0], arr[1], arr[4], arr[5]);
    printf("%d %d %d\n", RED, GREEN, BLUE);
    int *p = (int[]){7, 8, 9};
    printf("%d\n", p[0] + p[2]);
    return 0;
}
