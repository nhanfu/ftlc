#include <stdio.h>
int main(void) {
    char buf[16];
    int n = snprintf(buf, sizeof buf, "value=%d,%s", 12345, "abcdefghijklmnop");
    printf("n=%d buf=%s\n", n, buf);
    n = snprintf(NULL, 0, "%08.3f", 3.5);
    printf("n=%d\n", n);
    char small[4];
    n = snprintf(small, sizeof small, "%s", "xyz");
    printf("n=%d small=%s\n", n, small);
    n = sprintf(buf, "%x", 0xbeef);
    printf("n=%d buf=%s\n", n, buf);
    return 0;
}
