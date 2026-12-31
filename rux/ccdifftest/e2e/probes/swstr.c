#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
const char*n[]={"zero","one"};for(int i=0;i<4;i++){const char*s;switch(i){case 0:case 1:s=n[i];break;case 2:s="two";break;default:s="?";}printf("%s ",s);}puts("");
return 0;}
