extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src) {
    unsigned long arr[2];
    arr[0] = *src;
    arr[1] = *src;
    sink2(*(unsigned int *)((char *)arr + 4), *(unsigned int *)((char *)&arr[1] + 4));
}
int main(void) { unsigned long s = 5; f(&s); return 0; }
