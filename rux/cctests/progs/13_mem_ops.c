#include <stdio.h>
#include <string.h>
int main(void) {
    char buf[16] = "0123456789";
    memmove(buf + 2, buf, 6);
    buf[10] = 0;
    printf("%s\n", buf);
    memcpy(buf, "ABCD", 4);
    printf("%s\n", buf);
    memset(buf + 4, '*', 3);
    buf[7] = 0;
    printf("%s\n", buf);
    int x[4] = {1, 2, 3, 4}, y[4] = {1, 2, 9, 4};
    printf("%d %d\n", memcmp(x, y, 2 * sizeof(int)), memcmp(x, y, 3 * sizeof(int)) < 0);
    return 0;
}
