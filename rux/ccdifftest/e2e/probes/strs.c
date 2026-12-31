#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
char a[]="ab\0cd"; char b[3]="xyz"; char c[10]="q"; printf("%d %d %c %d %s\n",(int)sizeof a,(int)strlen(a),b[2],c[5],"con" "cat"); const char*w="\x41\102\n\t\\\""; printf("%s",w); printf("%c%c\n","abc"[1],2["abc"]);
return 0;}
