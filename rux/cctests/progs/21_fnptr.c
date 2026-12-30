#include <stdio.h>
typedef int (*binop)(int, int);
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
static int sub(int a, int b) { return a - b; }
static int apply(binop f, int a, int b) { return f(a, b); }
static binop table[] = {add, mul, sub};
int main(void) {
    const char *names[] = {"add", "mul", "sub"};
    for (int i = 0; i < 3; i++)
        printf("%s(7,3)=%d\n", names[i], apply(table[i], 7, 3));
    binop f = &mul;
    printf("%d %d\n", (*f)(4, 5), apply(sub, 1, 9));
    return 0;
}
