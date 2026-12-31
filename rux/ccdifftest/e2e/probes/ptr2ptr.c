#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int x=5; int*p=&x; int**q=&p; **q=9; int y=3; *q=&y; *p+=1; printf("%d %d\n",x,y); void*v=&x; *(int*)v=2; printf("%d\n",x); uintptr_t u=(uintptr_t)&x; printf("%d\n",*(int*)u); const int*c=&x; printf("%d\n",*c); int arr[3]={1,2,3}; int(*pa)[3]=&arr; printf("%d %d\n",(*pa)[2],(int)(pa+1==(void*)(arr+3)));
return 0;}
