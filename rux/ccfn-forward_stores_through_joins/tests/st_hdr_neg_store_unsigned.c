int sink;
int f(int n, unsigned short *p) {
  int i = 0;
  while (i < n) {
    short v = *(short *)p;
    if (v & 1) *p = (unsigned short)(0 - 3); else *p = 0x8001;
    sink += *(unsigned char *)p;
    i++;
  }
  return *p;
}
int main(void) { unsigned short a[1] = {1}; return f(5, a); }
