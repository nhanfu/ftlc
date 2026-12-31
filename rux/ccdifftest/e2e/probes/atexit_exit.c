#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
void b(void){puts("bye");}
int main(void){
atexit(b); puts("m"); exit(3);
return 0;}
