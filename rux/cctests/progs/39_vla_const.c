#include <stdio.h>
static int sum_vla(int n) {
    int buf[n];
    for (int i = 0; i < n; i++) buf[i] = i * i;
    int s = 0;
    for (int i = 0; i < n; i++) s += buf[i];
    return s;
}
int main(void) {
    printf("%d %d\n", sum_vla(5), sum_vla(10));
    const volatile int hw = 3;
    const int *cp = &hw;
    printf("%d\n", *cp + 1);
    return 0;
}
