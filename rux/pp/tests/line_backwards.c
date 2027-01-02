// #line moves the presumed line backwards: later tokens must still start their own lines









#9
int a;

int b;
#line 3 "other.c"
int c = /* spans
 two lines */ 1;


int d;
