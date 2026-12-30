#include <stdio.h>
int main(void) {
    int a = 0, b = 0;
    char word[32];
    double d = 0;
    unsigned x = 0;
    int n = sscanf("12 34 hello 2.5 ff", "%d %d %31s %lf %x", &a, &b, word, &d, &x);
    printf("n=%d a=%d b=%d word=%s d=%.2f x=%u\n", n, a, b, word, d, x);
    n = sscanf("key=val", "%[^=]=%s", word, word + 16);
    printf("n=%d key=%s\n", n, word);
    int c = 0;
    n = sscanf("abc", "%d", &c);
    printf("n=%d c=%d\n", n, c);
    return 0;
}
