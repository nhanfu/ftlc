#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    errno = 0;
    long v = strtol("99999999999999999999999", NULL, 10);
    printf("%d %d\n", errno == ERANGE, v == (v == 9223372036854775807L));
    errno = 0;
    FILE *f = fopen("/nonexistent/dir/file", "r");
    printf("%p %d\n", (void *)f, errno == ENOENT);
    printf("%s\n", strerror(EINVAL));
    return 0;
}
