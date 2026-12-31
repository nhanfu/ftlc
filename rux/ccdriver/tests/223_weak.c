#include <stdio.h>
__attribute__((weak)) int pick(void){return 1;}
__attribute__((weak)) int wv = 3;
int use(void){return pick()*10+wv;}
int main(){printf("%d %d\n",pick(),use());return 0;}
