#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
double s(int n,...){va_list a;va_start(a,n);double r=va_arg(a,double);r+=va_arg(a,int);r+=va_arg(a,double);va_end(a);return r;}int m(int n,...){va_list a,b;va_start(a,n);va_copy(b,a);int r=0;for(int i=0;i<n;i++){int v=va_arg(a,int);if(v>r)r=v;}r=r*100+va_arg(b,int);va_end(a);va_end(b);return r;}
int main(void){
printf("%g\n",s(3,1.5f,2,3.5)); printf("%d\n",m(4,3,9,2,7));
return 0;}
