#include <string.h>
char buf[32];
char *shift_right(char *p) { return memmove(p + 1, p, 7); }
void shift_left(char *p) { memmove(p, p + 2, 9); }
void wide(char *p) { memmove(p + 4, p, 16); }
int main(void) { shift_right(buf); shift_left(buf); wide(buf); return buf[0]; }
