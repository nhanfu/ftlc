#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %ld %s %c %g %u %d %d %d %d %g %g\n",1,2L,"s",67,1.5,3u,4,5,6,7,8.5,9.5); char b[50]; sprintf(b,"%5.2f|%-5d|%05d|%x|%+d|%%",3.14159,42,42,255,7); puts(b); printf("%*d|%.*s\n",6,42,2,"abcdef");
return 0;}
