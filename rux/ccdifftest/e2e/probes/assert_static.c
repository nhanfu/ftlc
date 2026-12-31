#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
_Static_assert(sizeof(int)==4,"y");
int main(void){
_Static_assert(1,"x"); puts("ok");
return 0;}
