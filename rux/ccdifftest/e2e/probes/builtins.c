#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %d %d %d %d\n",__builtin_popcount(255),__builtin_clz(1),__builtin_ctz(8),__builtin_popcountl(-1L),__builtin_clzl(1L)); if(__builtin_expect(1,1))puts("x"); printf("%x\n",__builtin_bswap32(0x11223344)); int r; printf("%d\n",__builtin_add_overflow(2147483647,1,&r)); 
return 0;}
