int addp(const int *a, int *b){ *b=*a+1; return *b; }
int f3(int a, char *s, int b){ return a*100 + s[0] + b; }
int main(void){ int x=5,y=0; return f3(addp(&x,&y), "hi", y); }
