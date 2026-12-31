#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int tw(int x){return 2*x;}int sq(int x){return x*x;}int ap(int f(int),int v){return f(f(v));}int(*pick(int k))(int){return k?sq:tw;}
int main(void){
printf("%d %d\n",ap(tw,3),ap(sq,4)); printf("%d\n",pick(1)(5));
return 0;}
