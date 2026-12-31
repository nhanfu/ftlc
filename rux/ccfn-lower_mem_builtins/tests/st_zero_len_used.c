#include <string.h>
char *cz(char *d, char *s) { return memcpy(d, s, 0); }
char *sz(char *d, int c) { return memset(d, c, 0); }
int main(void) { char a[8], b[8]; cz(a, b); return sz(a, 3)[0]; }
