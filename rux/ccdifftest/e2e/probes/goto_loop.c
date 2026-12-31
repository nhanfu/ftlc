#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int i=0,s=0; again: if(i<10){ if(i==5)goto skip; s+=i; skip: i++; goto again; } printf("%d\n",s); goto in; for(i=0;i<3;i++){ in: s+=100; } printf("%d %d\n",s,i);
return 0;}
