#include <stdio.h>
int main(void) {
    const char *s = "hello";
    printf("[%s] [%10s] [%-10s] [%.2s] [%8.3s]\n", s, s, s, s, s);
    printf("%s%%%s\n", "a", "b");
    char empty[1] = "";
    printf("[%s]\n", empty);
    printf("%s\n", "tail");
    return 0;
}
