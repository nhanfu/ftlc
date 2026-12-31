#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#define SW(x,y) do{int y=x;x=y+1;}while(0)
#define MAX(a,b) ((a)>(b)?(a):(b))
#define STR(x) #x
#define CAT(a,b) a##b
#define FM "%d"

int main(void){
int a=3; SW(a,b); printf("%d %d\n",MAX(a++,2),STR(x+y)[1]); printf("%d %s\n",CAT(1,2),__func__); printf(FM "\n",5);
return 0;}
