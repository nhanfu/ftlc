#include <string.h>
void z(void) { memset((void *)0, 0, 4); }
void w(char *p) { memcpy(p, (void *)0, 4); }
int main(void) { char a[4]; w(a); z(); return 0; }
