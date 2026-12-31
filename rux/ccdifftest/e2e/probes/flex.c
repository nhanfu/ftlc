#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct F{int n;int d[];};
int main(void){
struct F*f=malloc(sizeof*f+12); f->n=3; for(int i=0;i<3;i++)f->d[i]=i+1; printf("%d %d\n",(int)sizeof*f,f->d[0]+f->d[2]); free(f);
return 0;}
