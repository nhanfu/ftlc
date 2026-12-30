#include <stdio.h>
#include <string.h>
int main(void) {
    char a[32] = "hello";
    char b[32];
    strcpy(b, a);
    strcat(b, ", world");
    printf("%s %zu\n", b, strlen(b));
    printf("%d %d %d\n", strcmp("abc", "abd") < 0, strcmp("b", "a") > 0, strcmp("x", "x"));
    printf("%d\n", strncmp("prefix-A", "prefix-B", 7));
    char *p = strchr(b, 'o');
    char *q = strrchr(b, 'o');
    printf("%ld %ld\n", (long)(p - b), (long)(q - b));
    printf("%s\n", strstr(b, "wor"));
    strncpy(a, "abcdefgh", 3);
    a[3] = 0;
    printf("%s\n", a);
    printf("%p\n", (void *)strstr(b, "zzz"));
    return 0;
}
