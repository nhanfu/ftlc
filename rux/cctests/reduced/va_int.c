#include <stdio.h>
#include <stdarg.h>
static void lg(const char *fmt, ...) { va_list ap; va_start(ap, fmt); vprintf(fmt, ap); va_end(ap); }
int main(void) { lg("%d\n", 7); return 0; }
