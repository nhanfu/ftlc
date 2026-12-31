#include <string.h>
char buf[16];
void a(void) { memcpy(buf, "abcd", 4); }
void b(void) { memmove(buf + 1, "xyz", 3); }
int c(void) { return memcmp(buf, buf, 0); }
int main(void) { a(); b(); return c() + buf[0]; }
