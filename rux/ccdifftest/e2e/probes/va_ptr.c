#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
void w(char*o,const char*f,...){va_list a;va_start(a,f);vsprintf(o,f,a);va_end(a);}
int main(void){
char b[40]; w(b,"%d-%s",5,"z"); puts(b);
return 0;}
