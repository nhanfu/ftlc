#include <stdio.h>
struct __attribute__((packed)) P { char a; int b; };
int main(void) { printf("%d\n", (int)sizeof(struct P)); return 0; }
