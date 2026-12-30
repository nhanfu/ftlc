#include <stdio.h>
#include <ctype.h>
int main(void) {
    const char *s = "Hello, World 42!\t\n";
    int alpha = 0, digit = 0, space = 0, upper = 0, punct = 0;
    for (const char *p = s; *p; p++) {
        alpha += isalpha((unsigned char)*p) != 0;
        digit += isdigit((unsigned char)*p) != 0;
        space += isspace((unsigned char)*p) != 0;
        upper += isupper((unsigned char)*p) != 0;
        punct += ispunct((unsigned char)*p) != 0;
    }
    printf("alpha=%d digit=%d space=%d upper=%d punct=%d\n", alpha, digit, space, upper, punct);
    for (const char *p = "abcXYZ"; *p; p++) putchar(toupper(*p));
    putchar('\n');
    for (const char *p = "ABCxyz"; *p; p++) putchar(tolower(*p));
    putchar('\n');
    printf("%d %d\n", isxdigit('f') != 0, isxdigit('g') != 0);
    return 0;
}
