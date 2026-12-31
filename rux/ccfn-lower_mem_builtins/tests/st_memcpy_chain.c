#include <string.h>
struct pair { int a; long b; };
void copy_pair(struct pair *d, struct pair *s) { memcpy(d, s, sizeof(struct pair)); }
void copy_mid(char *d, char *s) { memcpy(d + 3, s + 5, 37); }
void zero_some(char *d) { memset(d, 0, 13); memset(d + 13, 0xab, 2); }
int main(void) { struct pair a = {1, 2}, b; char x[64], y[64]; copy_pair(&b, &a); copy_mid(x, y); zero_some(x); return b.a + x[0]; }
