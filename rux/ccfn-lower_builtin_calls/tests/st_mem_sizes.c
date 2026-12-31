#include <string.h>
char a[200], b[200];
void c0(void) { memcpy(a, b, 0); }
void c1(void) { memcpy(a, b, 1); }
void c2(char *d, char *s) { memcpy(d, s, 128); }
void c3(char *d, char *s) { memcpy(d, s, 129); }
void m0(char *d, char *s) { memmove(d, s, 3); }
void m1(char *d, char *s) { memmove(d, s, 32); }
void m2(char *d, char *s) { memmove(d, s, 33); }
int main(void) { c0(); c1(); c2(a, b); c3(a, b); m0(a, b); m1(a, b); m2(a, b); return a[0]; }
