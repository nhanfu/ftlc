extern void sink2(unsigned int, unsigned int);
void f(unsigned long *src) {
    unsigned long arr[8];
    arr[7] = *src;
    sink2(*(unsigned int *)&arr[7], *(unsigned int *)((char *)&arr[7] + 4));
}
int main(void) { unsigned long s = 5; f(&s); return 0; }
