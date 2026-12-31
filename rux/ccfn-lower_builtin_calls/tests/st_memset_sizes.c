#include <string.h>
char z[200];
void s0(char *d, int c) { memset(d, c, 0); }
void s3(char *d, int c) { memset(d, c, 3); }
void s5(char *d, int c) { memset(d, c, 5); }
void s7(char *d, int c) { memset(d, c, 7); }
void s64c(char *d) { memset(d, 0x5a, 64); }
void s65c(char *d) { memset(d, 0x5a, 65); }
void s9v(char *d, int c) { memset(d, c, 9); }
void s16(char *d) { memset(d, -1, 16); }
int main(void) { s0(z, 1); s3(z, 2); s5(z, 3); s7(z, 4); s64c(z); s65c(z); s9v(z, 7); s16(z); return z[0]; }
