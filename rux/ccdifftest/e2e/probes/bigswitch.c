#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int x){switch(x){case 0:return 0;case 1:return 37;case 2:return 74;case 3:return 10;case 4:return 47;case 5:return 84;case 6:return 20;case 7:return 57;case 8:return 94;case 9:return 30;case 10:return 67;case 11:return 3;case 12:return 40;case 13:return 77;case 14:return 13;case 15:return 50;case 16:return 87;case 17:return 23;case 18:return 60;case 19:return 97;case 20:return 33;case 21:return 70;case 22:return 6;case 23:return 43;case 24:return 80;case 25:return 16;case 26:return 53;case 27:return 90;case 28:return 26;case 29:return 63;case 30:return 100;case 31:return 36;}return -1;}
int main(void){
int s=0; for(int i=-2;i<40;i++)s=(s*31+f(i))%1000003; printf("%d\n",s);
return 0;}
