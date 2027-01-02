#include <cstdio>
#include <span>
static long twice(long v) { return v * 2; }
int main() {
    long span = 3, n = 100;
    if (n <= 65535 && span < twice(n)) {
        puts("less");
    }
}
