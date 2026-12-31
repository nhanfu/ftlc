#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%s %ld %g %c|%5s|%-5s|%.3s|%lu|%hhd|%hd|%lld|%zu\n","x",-1L,1e100,65,"ab","cd","abcdef",~0UL,(char)300,(short)70000,(long long)5,sizeof(int));printf("%d%%\n",5);printf("%p\n",(void*)0);
return 0;}
