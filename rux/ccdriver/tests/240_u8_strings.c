// u8"..." strings are ordinary char strings
#include <stdio.h>
#include <string.h>
int main(void){const char*s=u8"h\u00e9" " x";printf("%zu %zu %s %s\n",sizeof(u8"ab"),strlen(s),s,u8"z");int u8=3;printf("%d\n",u8);return 0;}
